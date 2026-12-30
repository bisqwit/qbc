#include "macro/screen_graphics.hh"

    // Mark visited pixels separately so a pre-existing fill color inside
    // the boundary does not stop traversal. Never recurse on the C++ stack.
    void Screen::Paint(std::pair<int,int> coord, int color, int edge)
    {
        VerifyColor(color);
        VerifyColor(edge);
        auto [w,h] = GraphicsDimensions;
        std::vector<bool> visited(std::size_t(w)*h);
        std::vector<std::pair<int,int>> pending;
        auto visit = [&](int x, int y)
        {
            if(x < 0 || y < 0 || x >= w || y >= h ||
               x < gfx_view.first.first || y < gfx_view.first.second ||
               x > gfx_view.second.first || y > gfx_view.second.second) return;
            auto i = std::size_t(y)*w+x;
            if(visited[i]) return;
            visited[i] = true;
            if(GetPixel(x,y) != edge) pending.emplace_back(x,y);
        };
        visit(coord.first,coord.second);
        while(!pending.empty())
        {
            auto [x,y] = pending.back();
            pending.pop_back();
            SetPixel(x,y,color);
            visit(x-1,y); visit(x+1,y);
            visit(x,y-1); visit(x,y+1);
        }
    }
