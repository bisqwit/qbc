#include "macro/print_methods.hh"
#include "macro/number_text.hh"

    template<class T> void B_WriteField(PrintStreamBase& out, const T& field)
    {
        if constexpr(B_OutputNumeric<T>)
            out << B_NumberText(field);
        else
            out << '"' << field << '"';
    }

    template<class... T> void B_WriteItems(PrintStreamBase& out, const T&... fields)
    {
        bool first = true;
        auto emit = [&](const auto& value) {
            if(!first) out << ',';
            B_WriteField(out,value);
            first = false;
        };
        (emit(fields), ...);
        out.DoCRLF();
    }
