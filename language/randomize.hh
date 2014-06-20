//$TOKEN        RANDOMIZE
//$STATEMENT    N

#include "macro/randomize.hh"

    void B_StmtRANDOMIZE(BAS_DBL n)
    {
        const std::uint_least16_t* words = (const std::uint_least16_t*) (&n);

        unsigned mask = words[2] ^ words[3];
        B_RANDOMIZE(mask);
    }

//$TOKEN        RANDOMIZE
//$STATEMENT    

#include "macro/randomize.hh"
#include "macro/stdin.hh"
#include "macro/stdout.hh"

    void B_StmtRANDOMIZE()
    {
        /* INPUT "Random Number Seed (-32768 to 32767)?"; seed
           Seed = (Seed & 0xFF0000FFu) | seed
        */
        InputStreamBase& i = GET_STDIN();
        PrintStreamBase& o = GET_STDOUT();
        BAS_INT result = 0;
        for(;;)
        {
            o << "Random Number Seed (-32768 to 32767)? ";
            i.BeginInput();
            i.InputTo(result);
            if(i.EndInputOkp()) break;
            o << i.GetRedoMsg();
        }
        o.DoCRLF();
        B_RANDOMIZE(result);
    }
