#include <tuple>
#include <utility>
#include "macro/stdin.hh"
#include "macro/input_to.hh"

    template<typename... T>
    void B_StmtINPUT(bool newline, const std::string& prompt, T&... targets)
    {
        auto& out = GET_STDOUT();
        for(;;)
        {
            out << prompt;
            std::string line;
            B_ReadResponse(line, newline);
            QbInputRecord input(line);
            std::tuple<T...> values;
            std::apply([&](auto&... v) { B_InputTo(input, v...); }, values);
            if(input.EndInputOkp())
            {
                std::tie(targets...) = std::move(values);
                return;
            }
            if(!newline) out.DoCRLF();
            out << "\nRedo from start\n";
        }
    }
