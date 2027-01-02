#include "macro/screen_graphics.hh"
#include <type_traits>
#include <span>
#include <algorithm>

    // GET stores the width in bits per plane and the height in rows.
    // The two words are little endian, regardless of the array element type.
    struct B_Image
    {
        std::span<unsigned char> bytes;
        unsigned bits = 1, planes = 1, width = 0, height = 0, stride = 0;

        void configure()
        {
            const auto capacity = bytes.size();
            if(!CurScreen->graphicsmode || capacity < 4) B_ERROR_ARGS(5,capacity);
            switch(CurScreen->colormode)
            {
                case ColorMode::mono: break;
                case ColorMode::CGA: bits = 2; break;
                case ColorMode::EGA: planes = 4; break;
                case ColorMode::S10: planes = 2; break;
                case ColorMode::S13: bits = 8; break;
                default: B_ERROR_ARGS(73,capacity);
            }
        }
        void dimensions(unsigned wbits, unsigned h)
        {
            const auto capacity = bytes.size();
            if(!wbits || wbits>65535 || wbits%bits || !h || h>65535) B_ERROR_ARGS(5,wbits,h,capacity,bits,planes);
            width = wbits/bits;
            height = h;
            stride = (wbits+7)/8;
            if(height > (capacity-4)/(stride*planes)) B_ERROR_ARGS(5,wbits,h,capacity,bits,planes);
        }
        unsigned char& cell(unsigned x, unsigned y, unsigned plane)
        {
            return bytes[4 + (y*planes + plane)*stride + x*bits/8];
        }
    };

    template<class T, std::size_t N>
    B_Image B_ImageBuffer(T (&data)[N])
    {
        if constexpr(!std::is_arithmetic_v<std::remove_all_extents_t<T>>) B_ERROR(13);
        return {{reinterpret_cast<unsigned char*>(&data), sizeof(data)}};
    }
    template<class T>
    auto B_ImageBuffer(T& data) -> decltype(data.container.size(), B_Image{})
    {
        using Element = typename std::decay_t<decltype(data.container)>::value_type;
        if constexpr(!std::is_arithmetic_v<Element>) B_ERROR(13);
        return {{reinterpret_cast<unsigned char*>(data.container.data()), data.container.size()*sizeof(Element)}};
    }
    template<class T>
    auto B_ImageBuffer(const T& data) -> decltype(data.Storage(), B_Image{})
    {
        auto [ptr,count] = data.Storage();
        if constexpr(!std::is_arithmetic_v<std::remove_pointer_t<decltype(ptr)>>) B_ERROR(13);
        return {{reinterpret_cast<unsigned char*>(ptr), count*sizeof(*ptr)}};
    }

    template<class Data>
    void B_GetImage(bool step1, double x1, double y1, bool step2, double x2, double y2, Data& data)
    B_TRACE_BEGIN
    {
        auto image = B_ImageBuffer(data);
        image.configure();
        auto [left,top] = CurScreen->TranslateCoord(step1,x1,y1);
        auto [right,bottom] = CurScreen->TranslateCoord(step2,x2,y2);
        if(left>right) std::swap(left,right);
        if(top>bottom) std::swap(top,bottom);
        auto [lo,hi] = CurScreen->GetGFXview();
        if(left<lo.first || top<lo.second || right>hi.first || bottom>hi.second
           || CurScreen->GetPixel(left,top)<0 || CurScreen->GetPixel(right,bottom)<0) B_ERROR(5);

        unsigned wbits = (right-left+1)*image.bits;
        image.dimensions(wbits,bottom-top+1);
        auto p = image.bytes;
        p[0] = wbits; p[1] = wbits>>8;
        p[2] = image.height; p[3] = image.height>>8;
        std::ranges::fill(p.subspan(4, image.height*image.stride*image.planes), 0);
        for(unsigned y=0; y<image.height; ++y)
            for(unsigned x=0; x<image.width; ++x)
            {
                unsigned c = CurScreen->GetPixel(left+x,top+y);
                unsigned shift = 8-image.bits-(x*image.bits)%8;
                for(unsigned n=0; n<image.planes; ++n)
                    image.cell(x,y,n) |= ((c>>n) & ((1u<<image.bits)-1)) << shift;
            }
    }
    B_TRACE_END(step1,x1,y1,step2,x2,y2)

    enum class B_Blit { Xor, And, Or, Pset, Preset };
    template<class Data>
    void B_PutImage(bool step, double x0, double y0, Data& data, B_Blit op)
    B_TRACE_BEGIN
    {
        auto image = B_ImageBuffer(data);
        image.configure();
        const auto p = image.bytes;
        image.dimensions(p[0]+256*p[1],p[2]+256*p[3]);
        auto [left,top] = CurScreen->TranslateCoord(step,x0,y0);
        auto [lo,hi] = CurScreen->GetGFXview();
        unsigned mask = (1u<<(image.bits*image.planes))-1;
        for(unsigned y=0; y<image.height; ++y)
        {
            long long dy = top + static_cast<long long>(y);
            if(dy<lo.second || dy>hi.second) continue;
            for(unsigned x=0; x<image.width; ++x)
            {
                long long dx = left + static_cast<long long>(x);
                if(dx<lo.first || dx>hi.first) continue;
                unsigned c = 0, shift = 8-image.bits-(x*image.bits)%8;
                for(unsigned n=0; n<image.planes; ++n)
                    c |= ((image.cell(x,y,n)>>shift) & ((1u<<image.bits)-1)) << n;
                switch(op)
                {
                    case B_Blit::Xor: c ^= CurScreen->GetPixel(dx,dy); break;
                    case B_Blit::And: c &= CurScreen->GetPixel(dx,dy); break;
                    case B_Blit::Or: c |= CurScreen->GetPixel(dx,dy); break;
                    case B_Blit::Preset: c ^= mask; break;
                    case B_Blit::Pset: break;
                }
                CurScreen->SetPixel(dx,dy,c);
            }
        }
    }
    B_TRACE_END(step,x0,y0,op)
