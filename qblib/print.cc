#include <sstream>
#include <qblib/stream.hh>

PrintStreamBase& PrintStreamBase::operator<< (const BAS_INT v)
{
    WriteWithFitCheck( std::to_string(v) ); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const BAS_LNG v)
{
    WriteWithFitCheck( std::to_string(v) ); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const BAS_ULONG v)
{
    WriteWithFitCheck( std::to_string(v) ); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const BAS_SGN v)
{
    WriteWithFitCheck( std::to_string(v) ); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const BAS_DBL v)
{
    WriteWithFitCheck( std::to_string(v) ); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const BAS_STR& v)
{
    WriteWithFitCheck(v); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const long long int v)
{
    WriteWithFitCheck( std::to_string(v) ); return *this;
}

PrintStreamBase& PrintStreamBase::operator<< (const char* v)
{
    WriteWithFitCheck(v); return *this;
}
PrintStreamBase& PrintStreamBase::operator<< (const char v)
{
    WriteWithFitCheck(&v, 1); return *this;

}
void PrintStreamBase::WriteWithFitCheck(const void* buf, size_t n)
{
    CheckFit(n);
    Write(buf, n);
}
void PrintStreamBase::DoSPC(int count)
{
    if(count < 0) count = 0;
    int xpos = GetXpos();
    unsigned xsize = GetXsize();
    if(xsize) count %= xsize;
    std::string spaces(count, ' ');
    Write(&spaces[0], spaces.size());
}
void PrintStreamBase::DoTAB(int newpos)
{
    --newpos;
    if(newpos < 0) newpos = 0;
    int xpos = GetXpos();
    unsigned xsize = GetXsize();
    if(xsize) newpos %= xsize;
    
    if(newpos < xpos) { xpos=newpos=0; DoCRLF(); }
    if(newpos > xpos) Write(std::string(newpos-xpos, ' '));
}
void PrintStreamBase::DoNextTAB()
{
    const unsigned ColumnWidth = 14;
    static const char SpaceBuf[ColumnWidth+1] = "              ";
    int xpos = GetXpos();
    int columnpos   = xpos % ColumnWidth;
    int need_spaces = ColumnWidth - columnpos;
    if(CheckFit(need_spaces))
        Write(SpaceBuf, need_spaces);
}
bool PrintStreamBase::CheckFit(int n_columns)
{
    int xsize = GetXsize(); if(!xsize) return true;
    int xpos = GetXpos();
    if(xpos+n_columns < xsize) return true;
    if(xpos > 0) DoCRLF();
    return false;
}
