//$TOKEN        CLS
//$STATEMENT    n

    void B_StmtCLS(int type) // clear_level (0/1/2/-1)
    {
        if(type == -1)
        {
            // In text modes, type=2. In graphics modes, type=1.
            type = 2;
        }

        switch(type)
        {
            case 0:
                // TODO: In graphics modes, draw filled rectangle in whole screen using GetBackgroundColor()
                //       In text modes, draw spaces using GetBackgroundColor() and ScreenPOKE() in whole screen
                //       Then, set cursor at ViewPrint() top-left corner
                break;
            case 1:
                // TODO: GetGFXview()
                // TODO: Draw filled rectangle in that region using GetBackgroundColor()
                break;
            case 2:
                // TODO: In graphics modes, draw filled rectangle in ViewPrint() region using GetBackgroundColor()
                //       In text modes, draw spaces using GetBackgroundColor() and ScreenPOKE() in ViewPrint() region
                //       Then, set cursor at ViewPrint() top-left corner
                break;
            default: B_ERROR(5); // Illegal function call
        }
    }
