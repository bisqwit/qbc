//$TOKEN        LINE
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N)?,n?,?,N

#include "macro/line.hh"

    void B_StmtLINE(bool step1, double x1,double y1,
                    bool step2, double x2,double y2,
                    int color=-1, int style=-1)
    {
        std::pair<int,int> coord1 = CurScreen->TranslateCoord(step1,x1,y1);
        std::pair<int,int> coord2 = CurScreen->TranslateCoord(step2,x2,y2);

        if(color==-1) color=CurScreen->GetFGC();

        CurScreen->Line(coord1.first,coord1.second,
                        coord2.first,coord2.second,
                        color,style);
    }

//$TOKEN        LINE
//$STATEMENT                  - [<STEP>](N,N)?,n?,?,N

#include "macro/line.hh"

    void B_StmtLINE(bool step2, double x2,double y2,
                    int color=-1, int style=-1)
    {
        std::pair<int,int> coord2 = CurScreen->TranslateCoord(step2,x2,y2);

        if(color==-1) color=CurScreen->GetFGC();

        CurScreen->Line(GFXcursor.first, GFXcursor.second,
                        coord2.first,coord2.second,
                        color,style);
    }

//$TOKEN        LINE
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N)?,n?,"B"?,N
//$NAME         B_Rectangle($1,$2,$3,$4,$5,$6,$7,$8)

#include "macro/rectangle.hh"

    void B_Rectangle(bool step1, double x1,double y1,
                     bool step2, double x2,double y2,
                     int color=-1, int style=-1)
    {
        std::pair<int,int> coord1 = CurScreen->TranslateCoord(step1,x1,y1);
        std::pair<int,int> coord2 = CurScreen->TranslateCoord(step2,x2,y2);

        if(color==-1) color=CurScreen->GetFGC();

        CurScreen->Rectangle(coord1.first,coord1.second,
                             coord2.first,coord2.second,
                             color,style);
    }

//$TOKEN        LINE
//$STATEMENT                  - [<STEP>](N,N)?,n?,"B"?,N
//$NAME         B_Rectangle($1,$2,$3,$4,$5)

#include "macro/rectangle.hh"

    void B_Rectangle(bool step2, double x2,double y2,
                     int color=-1, int style=-1)
    {
        std::pair<int,int> coord2 = CurScreen->TranslateCoord(step2,x2,y2);

        if(color==-1) color=CurScreen->GetFGC();

        CurScreen->Rectangle(GFXcursor.first, GFXcursor.second,
                             coord2.first,coord2.second,
                             color,style);
    }


//$TOKEN        LINE
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N)?,n?,"BF"?,N

#include "macro/screen_base.hh"

    void B_FilledRectangle(bool step1, double x1,double y1,
                           bool step2, double x2,double y2,
                           int color=-1, int=0)
    {
        std::pair<int,int> coord1 = CurScreen->TranslateCoord(step1,x1,y1);
        std::pair<int,int> coord2 = CurScreen->TranslateCoord(step2,x2,y2);

        if(color==-1) color=CurScreen->GetFGC();

        CurScreen->FilledRectangle(coord1.first,coord1.second,
                                   coord2.first,coord2.second,
                                   color);
    }

//$TOKEN        LINE
//$STATEMENT                  - [<STEP>](N,N)?,n?,"BF"?,N

#include "macro/screen_base.hh"

    void B_FilledRectangle(bool step2, double x2,double y2,
                           int color=-1, int=0)
    {
        std::pair<int,int> coord2 = CurScreen->TranslateCoord(step2,x2,y2);

        if(color==-1) color=CurScreen->GetFGC();

        CurScreen->FilledRectangle(GFXcursor.first, GFXcursor.second,
                                   coord2.first,coord2.second,
                                   color);
    }
