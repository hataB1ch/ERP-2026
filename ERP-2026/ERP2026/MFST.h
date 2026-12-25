#pragma once
#include <stack>
#include <vector>
#include <ostream>
#include <iomanip>
#include "GRB.h"
#include "Lex.h"

#define MFST_DIAGN_MAXSIZE 2 * ERROR_MAXSIZE_MESSAGE
#define MFST_DIAGN_NUMBER 3

#define MFST_TRACE_START(out) (out) << std::setw(4) << std::left << "Шаг" << ": " \
    << std::setw(20) << std::left << "Правило" \
    << std::setw(30) << std::left << "Входная лента" \
    << std::setw(20) << std::left << "Стек" \
    << std::endl;

class MFSTSTSTACK : public std::stack<short>
{
public:
    using std::stack<short>::c;
};

namespace MFST
{
    struct MfstState
    {
        int lenta_position = 0;
        short nrule = -1;
        short nrulechain = -1;
        MFSTSTSTACK st;

        MfstState() {}
        MfstState(int pposition, MFSTSTSTACK pst, short pnrule, short pnrulechain);
    };

    class MFSTSTATE : public std::stack<MfstState>
    {
    public:
        using std::stack<MfstState>::c;
    };

    struct Mfst
    {
        enum RC_STEP
        {
            NS_OK,
            NS_NORULE,
            NS_NORULECHAIN,
            NS_ERROR,
            TS_OK,
            TS_NOK,
            LENTA_END,
            SURPRISE
        };

        struct MfstDiagnosis
        {
            int lenta_position = -1;
            RC_STEP rc_step = SURPRISE;
            short nrule = -1;
            short nrule_chain = -1;

            MfstDiagnosis() {}
            MfstDiagnosis(int plenta_position, RC_STEP prc_step, short pnrule, short pnrule_chain);
        } diagnosis[MFST_DIAGN_NUMBER];

        std::vector<GRBALPHABET> lenta;
        int lenta_position = 0;
        short nrule = -1;
        short nrulechain = -1;
        int lenta_size = 0;
        GRB::Greibach grebach;
        LEX::LEX lex;
        MFSTSTSTACK st;
        MFSTSTATE storestate;
        int traceStep = -1;
        std::ostream* traceOut = nullptr;
        Error::ERROR entryError{};

        struct Deducation
        {
            int size = 0;
            std::vector<short> nrules;
            std::vector<short> nrulechains;
        } deducation;

        Mfst() {}
        Mfst(LEX::LEX plex, const GRB::Greibach& pgrebach);

        char* getCSt(char* buf, int bufSize = 205) const;
        char* getCLenta(char* buf, int pos, int n = 25) const;
        char* getDiagnosis(short n, char* buf) const;
        Error::ERROR diagnosisToError(const MfstDiagnosis& d) const;
        Error::ERROR getSyntaxError() const;
        bool checkMainEntry(Error::ERROR& outErr) const;
        bool savestate();
        bool reststate();
        bool push_chain(const GRB::Rule::Chain& chain);
        RC_STEP step();
        bool start(std::ostream* pTraceOut = nullptr);
        bool savediagnosis(RC_STEP pprc_step);
        void printrules(std::ostream* out) const;
        bool savededucation();
    };
};
