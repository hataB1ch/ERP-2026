#include "MFST.h"
#include <algorithm>
#include <cstdio>

#define ISNS(n) GRB::Rule::Chain::isN(n)

#define MFST_TRACE1 \
    if (traceOut != nullptr) { \
        *traceOut << std::setw(4) << std::left << ++traceStep << ": " \
            << std::setw(20) << std::left << rule.getCRule(rbuf, nrulechain) \
            << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
            << std::setw(20) << std::left << getCSt(sbuf) << std::endl; \
    }

#define MFST_TRACE2 \
    if (traceOut != nullptr) { \
        *traceOut << std::setw(4) << std::left << traceStep << ": " \
            << std::setw(20) << std::left << " " \
            << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
            << std::setw(20) << std::left << getCSt(sbuf) << std::endl; \
    }

#define MFST_TRACE3 \
    if (traceOut != nullptr) { \
        *traceOut << std::setw(4) << std::left << ++traceStep << ": " \
            << std::setw(20) << std::left << " " \
            << std::setw(30) << std::left << getCLenta(lbuf, lenta_position) \
            << std::setw(20) << std::left << getCSt(sbuf) << std::endl; \
    }

#define MFST_TRACE4(c) \
    if (traceOut != nullptr) { \
        *traceOut << std::setw(4) << std::left << ++traceStep << ": " \
            << std::setw(20) << std::left << (c) << std::endl; \
    }

#define MFST_TRACE5(c) \
    if (traceOut != nullptr) { \
        *traceOut << std::setw(4) << std::left << traceStep << ": " \
            << std::setw(20) << std::left << (c) << std::endl; \
    }

#define MFST_TRACE6(c, k) \
    if (traceOut != nullptr) { \
        *traceOut << std::setw(4) << std::left << traceStep << ": " \
            << std::setw(20) << std::left << (c) << (k) << std::endl; \
    }

#define MFST_TRACE7(out, pos, ruleStr) \
    if ((out) != nullptr) { \
        *(out) << std::setw(4) << std::left << (pos) << ": " \
            << std::setw(20) << std::left << (ruleStr) << std::endl; \
    }

namespace MFST
{
    MfstState::MfstState(int pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain)
        : lenta_position(pposition), nrule(pnrule), nrulechain(pnrulechain), st(pst)
    {
    }

    Mfst::MfstDiagnosis::MfstDiagnosis(int plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain)
        : lenta_position(plenta_position), rc_step(prc_step), nrule(pnrule), nrule_chain(pnrule_chain)
    {
    }

    Mfst::Mfst(LEX::LEX plex, const GRB::Greibach& pgrebach)
        : grebach(pgrebach), lex(plex)
    {
        lenta_size = lex.lextable.size;
        lenta.resize(lenta_size);
        for (int k = 0; k < lenta_size; ++k)
            lenta[k] = GRB::Rule::Chain::T(lex.lextable.table[k].lexema);

        st.push(grebach.stbottomT);
        st.push(grebach.startN);
    }

    Mfst::RC_STEP Mfst::step()
    {
        char rbuf[205]{}, sbuf[205]{}, lbuf[1024]{};
        RC_STEP rc = SURPRISE;
        if (lenta_position < lenta_size)
        {
            if (st.empty())
            {
                MFST_TRACE4("TS_NOK/NS_NORULECHAIN")
                rc = reststate() ? TS_NOK : NS_NORULECHAIN;
            }
            else if (ISNS(st.top()))
            {
                GRB::Rule rule;
                if ((nrule = grebach.getRule(st.top(), rule)) >= 0)
                {
                    GRB::Rule::Chain chain;
                    if ((nrulechain = rule.getNextChain(lenta[lenta_position], chain, static_cast<short>(nrulechain + 1))) >= 0)
                    {
                        MFST_TRACE1
                        savestate();
                        st.pop();
                        push_chain(chain);
                        rc = NS_OK;
                        MFST_TRACE2
                    }
                    else
                    {
                        MFST_TRACE4("TNS_NORULECHAIN/NS_NORULE")
                        savediagnosis(NS_NORULECHAIN);
                        rc = reststate() ? NS_NORULECHAIN : NS_NORULE;
                    }
                }
                else
                {
                    rc = NS_ERROR;
                }
            }
            else if (st.top() == lenta[lenta_position])
            {
                lenta_position++;
                st.pop();
                nrulechain = -1;
                rc = TS_OK;
                MFST_TRACE3
            }
            else
            {
                MFST_TRACE4("TS_NOK/NS_NORULECHAIN")
                rc = reststate() ? TS_NOK : NS_NORULECHAIN;
            }
        }
        else
        {
            rc = LENTA_END;
            MFST_TRACE4("LENTA_END")
        }
        return rc;
    }

    bool Mfst::push_chain(const GRB::Rule::Chain& chain)
    {
        for (int k = chain.size - 1; k >= 0; --k)
            st.push(chain.nt[k]);
        return true;
    }

    bool Mfst::savestate()
    {
        storestate.push(MfstState(lenta_position, st, nrule, nrulechain));
        MFST_TRACE6("SAVESTATE:", storestate.size())
        return true;
    }

    bool Mfst::reststate()
    {
        if (storestate.empty())
            return false;

        const MfstState& state = storestate.top();
        lenta_position = state.lenta_position;
        st = state.st;
        nrule = state.nrule;
        nrulechain = state.nrulechain;
        storestate.pop();
        char sbuf[205]{}, lbuf[1024]{};
        MFST_TRACE5("RESSTATE")
        MFST_TRACE2
        return true;
    }

    bool Mfst::savediagnosis(RC_STEP prc_step)
    {
        short k = 0;
        while (k < MFST_DIAGN_NUMBER && lenta_position <= diagnosis[k].lenta_position)
            ++k;

        if (k < MFST_DIAGN_NUMBER)
        {
            diagnosis[k] = MfstDiagnosis(lenta_position, prc_step, nrule, nrulechain);
            for (short j = static_cast<short>(k + 1); j < MFST_DIAGN_NUMBER; ++j)
                diagnosis[j].lenta_position = -1;
            return true;
        }
        return false;
    }

    bool Mfst::start(std::ostream* pTraceOut)
    {
        traceOut = pTraceOut;
        traceStep = -1;
        entryError = Error::ERROR{};

        RC_STEP rc_step = step();
        while (rc_step == NS_OK || rc_step == NS_NORULECHAIN || rc_step == TS_OK || rc_step == TS_NOK)
            rc_step = step();

        if (rc_step == LENTA_END)
        {
            MFST_TRACE4("------>LENTA_END")
            if (traceOut != nullptr)
                *traceOut << "-------------------------------------------------------------------------------------" << std::endl;

            if (!checkMainEntry(entryError))
                return false;

            if (traceOut != nullptr)
            {
                *traceOut << std::setw(4) << std::left << 0 << ": всего лексем " << lenta_size
                          << ", синтаксический анализ выполнен без ошибок" << std::endl;
            }
            return true;
        }

        switch (rc_step)
        {
        case NS_NORULE:
            MFST_TRACE4("------>NS_NORULE")
            if (traceOut != nullptr)
            {
                *traceOut << "-------------------------------------------------------------------------------------" << std::endl;
                char buf[MFST_DIAGN_MAXSIZE]{};
                if (getDiagnosis(0, buf)[0] != '\0')
                    *traceOut << buf << std::endl;
            }
            break;
        case NS_NORULECHAIN:
            MFST_TRACE4("------>NS_NORULECHAIN")
            break;
        case NS_ERROR:
            MFST_TRACE4("------>NS_ERROR")
            break;
        case SURPRISE:
            MFST_TRACE4("------>SURPRISE")
            break;
        default:
            break;
        }
        return false;
    }

    char* Mfst::getCSt(char* buf, int bufSize) const
    {
        const int maxChars = (std::min)(static_cast<int>(st.size()), bufSize - 1);
        for (int idx = 0; idx < maxChars; ++idx)
        {
            const short p = st.c[static_cast<int>(st.size()) - 1 - idx];
            buf[idx] = GRB::Rule::Chain::alphabet_to_char(p);
        }
        buf[maxChars] = 0x00;
        return buf;
    }

    char* Mfst::getCLenta(char* buf, int pos, int n) const
    {
        if (pos < 0) pos = 0;
        if (pos > lenta_size) pos = lenta_size;
        const int limit = (std::min)(n, 1023);
        const int endPos = (std::min)(pos + limit, lenta_size);
        for (int i = pos; i < endPos; ++i)
            buf[i - pos] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
        buf[endPos - pos] = 0x00;
        return buf;
    }

    Error::ERROR Mfst::diagnosisToError(const MfstDiagnosis& d) const
    {
        if (d.lenta_position >= 0)
        {
            const int lpos = d.lenta_position;
            const int sn = (lpos < lex.lextable.size)
                ? lex.lextable.table[lpos].sn
                : (lex.lextable.size > 0 ? lex.lextable.table[lex.lextable.size - 1].sn : 1);

            const int errid = (lpos > 0 && lpos < lenta_size && lenta[lpos] == GRB::Rule::Chain::T('$'))
                ? 611
                : grebach.getRule(d.nrule).iderror;

            return Error::geterrorin(errid, sn, -1);
        }
        return Error::geterrorin(600, 1, -1);
    }

    Error::ERROR Mfst::getSyntaxError() const
    {
        if (entryError.id != 0)
            return entryError;
        return diagnosisToError(diagnosis[0]);
    }

    bool Mfst::checkMainEntry(Error::ERROR& outErr) const
    {
        int mainCount = 0;
        for (int k = 0; k + 2 < lex.lextable.size; ++k)
        {
            if (lex.lextable.table[k].lexema != LEX_FUNC)
                continue;

            const int namePos = (lex.lextable.table[k + 1].lexema == LEX_TYPE) ? (k + 2) : (k + 1);
            if (namePos >= lex.lextable.size || lex.lextable.table[namePos].lexema != LEX_ID)
                continue;

            const int idxTi = lex.lextable.table[namePos].idxTi;
            if (idxTi >= 0 && idxTi < lex.idtable.size && lex.idtable.table[idxTi].id == "main")
            {
                ++mainCount;
                if (mainCount > 1)
                {
                    outErr = Error::geterrorin(612, lex.lextable.table[namePos].sn, -1);
                    return false;
                }
            }
        }

        if (mainCount == 0)
        {
            outErr = Error::geterrorin(601, 1, -1);
            return false;
        }
        return true;
    }

    char* Mfst::getDiagnosis(short n, char* buf) const
    {
        buf[0] = '\0';
        if (n >= 0 && n < MFST_DIAGN_NUMBER && diagnosis[n].lenta_position >= 0)
        {
            const Error::ERROR err = diagnosisToError(diagnosis[n]);
            sprintf_s(buf, MFST_DIAGN_MAXSIZE, "Ошибка %d [%s] Строка %d: %s", err.id, Error::getcode(err.id), err.inext.line, err.message);
        }
        return buf;
    }

    void Mfst::printrules(std::ostream* out) const
    {
        if (out == nullptr)
            return;
        *out << "---- Последовательность правил (дерево вывода) ------" << std::endl;
        char rbuf[205]{};
        for (size_t k = 0; k < storestate.size(); ++k)
        {
            const MfstState& state = storestate.c[k];
            const GRB::Rule rule = grebach.getRule(state.nrule);
            MFST_TRACE7(out, state.lenta_position, rule.getCRule(rbuf, state.nrulechain))
        }
    }

    bool Mfst::savededucation()
    {
        deducation.size = static_cast<int>(storestate.size());
        deducation.nrules.resize(deducation.size);
        deducation.nrulechains.resize(deducation.size);
        for (int k = 0; k < deducation.size; ++k)
        {
            const MfstState& state = storestate.c[static_cast<size_t>(k)];
            deducation.nrules[k] = state.nrule;
            deducation.nrulechains[k] = state.nrulechain;
        }
        return true;
    }
}
