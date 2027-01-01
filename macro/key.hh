#include "macro/traps.hh"
#include "macro/inkeys.hh"
#include "macro/stdout.hh"
#include <cmath>

    static std::string B_SoftKey[32];
    static std::pair<unsigned,unsigned> B_CustomKey[26];
    static bool B_KeyLineVisible=false;

    static unsigned B_KeyNumber(double value,bool all=false)
    {
        value=std::nearbyint(value);
        if((value>=1 && value<=25) || value==30 || value==31 || (all && value==0))
            return unsigned(value);
        B_ERROR(5);
    }
    static bool B_HandleKey(unsigned scan,unsigned flags)
    {
        unsigned n=0;
        if(scan>=59 && scan<=68) n=scan-58;
        else if(scan==87 || scan==88) n=scan-57;
        else if((flags&128) || !(flags&32))
        {
            if(scan==72) n=11;
            if(scan==75) n=12;
            if(scan==77) n=13;
            if(scan==80) n=14;
        }
        if(!n || !B_KeyTraps[n].armed())
        {
            for(unsigned k=15;k<=25;++k)
                if(B_CustomKey[k]==std::make_pair(flags,scan) && B_KeyTraps[k].armed())
                { n=k; break; }
        }
        if(n && B_KeyTraps[n].armed())
        {
            B_KeyTraps[n].signal();
            return true;
        }
        if(n && !B_SoftKey[n].empty())
        {
            for(char c:B_SoftKey[n]) B_Keys.emplace_back(1,c);
            return true;
        }
        return false;
    }

    static void B_UpdateKeyMode()
    {
        B_KeyHook=B_HandleKey;
        B_KeyActive=std::any_of(std::begin(B_KeyTraps),std::end(B_KeyTraps),
                                [](auto& t){ return t.armed(); });
        if(B_KeyActive)
        {
            B_KeyMode.enable();
            B_ReadTrapKeys=B_PollTrapKeys;
            B_EnableTraps();
        }
        else B_ReadTrapKeys=nullptr;
    }

    void B_OnKey(double number,unsigned target)
    {
        B_KeyTraps[B_KeyNumber(number)].bind(target);
        B_UpdateKeyMode();
    }
    void B_KeyControl(double number,int state)
    {
        auto n=B_KeyNumber(number,true);
        if(n) B_KeyTraps[n].control(state);
        else for(auto& trap:B_KeyTraps) trap.control(state);
        B_UpdateKeyMode();
    }

    // Write directly to the last row, preserving the program's cursor.
    static void B_DrawKeys()
    {
        auto& screen=*CurScreen;
        auto [w,h]=screen.TextDimensions;
        if(w<=0 || h<2) return;
        std::string row(w,' ');
        if(B_KeyLineVisible)
        {
            if(screen.view_print.second==h && screen.view_print.first<h)
            {
                screen.view_print.second=h-1;
                screen.key_row_reserved=true;
            }
            for(int i=0;i<10 && i*8<w;++i)
            {
                row[i*8]=char('0'+(i+1)%10);
                const auto& text=B_SoftKey[i+1];
                for(int j=0;j<6 && i*8+1+j<w && j<int(text.size());++j)
                    row[i*8+1+j]=(unsigned char)text[j]<32 ? ' ' : text[j];
            }
        }
        for(int x=0;x<w;++x) screen.ScreenPOKE(x+1,h,false,(unsigned char)row[x]);
        if(screen.terminal())
        {
            auto cursor=screen.GetCursorPos();
            screen.SetCursorPos({1,h});
            B_WriteTtyText(row.data(),row.size());
            screen.SetCursorPos(cursor);
        }
    }
    void B_DefineKey(double number,const std::string& value)
    {
        unsigned n=B_KeyNumber(number);
        if(n>=15 && n<=25)
        {
            if(value.size()!=2) B_ERROR(5);
            unsigned flags=(unsigned char)value[0];
            if(flags&3) flags|=3; // either Shift
            B_CustomKey[n]={flags,(unsigned char)value[1]};
        }
        else
        {
            if(n>=11 && n<=14) B_ERROR(5);
            B_SoftKey[n]=value.substr(0,15);
            B_HasMacros=std::any_of(std::begin(B_SoftKey),std::end(B_SoftKey),
                                    [](const auto& text){ return !text.empty(); });
            if(B_KeyLineVisible) B_DrawKeys();
        }
        B_KeyHook=B_HandleKey;
    }
    void B_KeyDisplay(int mode)
    {
        if(mode==2)
        {
            for(unsigned i=1;i<=12;++i)
            {
                auto& out=GET_STDOUT();
                out.Write("F"+std::to_string(i)+" "+B_SoftKey[i<=10 ? i : i+19]);
                out.DoCRLF();
            }
            return;
        }
        if(B_KeyLineVisible==(mode>0)) return;
        B_KeyLineVisible=mode>0;
        B_RedrawKeys=B_KeyLineVisible ? B_DrawKeys : nullptr;
        if(!B_KeyLineVisible && CurScreen->key_row_reserved)
        {
            CurScreen->view_print.second=CurScreen->TextDimensions.second;
            CurScreen->key_row_reserved=false;
        }
        B_DrawKeys();
    }
