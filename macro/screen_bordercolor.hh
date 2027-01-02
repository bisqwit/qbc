#include <algorithm>
#include <span>

void Screen::SetBorderColor(int c)
{
    c = VerifyColor(c);
    if(graphicsmode)
    {
        const auto [width, height] = GraphicsDimensions;
        const auto band = stride * border;
        for(auto& page: pages)
        {
            std::span pixels(page.GraphicsBuffer);
            std::ranges::fill(pixels.first(band), c);
            std::ranges::fill(pixels.subspan((height + border) * stride, band), c);
            for(int y=0; y<height; ++y)
            {
                auto row = pixels.subspan((y + border) * stride, stride);
                std::ranges::fill(row.first(border), c);
                std::ranges::fill(row.subspan(width + border, border), c);
            }
        }
    }
}
