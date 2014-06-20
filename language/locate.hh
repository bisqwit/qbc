//$TOKEN        LOCATE
//$STATEMENT    n?,n?,n?,n?,n

    void B_StmtLOCATE(int row,int col,int c_vis,int c_start,int c_stop=-1)
    {
        if(row != -1 || col != -1)
        {
            std::pair<int,int> pos;
            if(row == -1 || col == -1) pos = CurScreen->GetCursorPos();
            if(col != -1) pos.first = col;
            if(row != -1) pos.second = row;
            CurScreen->SetCursorPos(pos);
        }
        if(c_vis != -1)
            CurScreen->SetCursorVisibility(c_vis);
        if(c_start != -1 || c_stop != -1)
            CurScreen->SetCursorSize(c_start, c_stop);
    }

    void B_StmtLOCATE(int row,int col,int c_vis)
    {
        B_StmtLOCATE(row,col,c_vis,-1,-1);
    }

    void B_StmtLOCATE(int row,int col=-1)
    {
        B_StmtLOCATE(row,col,-1);
    }

    inline void B_StmtLOCATE()
    {
        // LOCATE without parameters is a valid statement.
        // Without parameters, LOCATE does nothing
    }
