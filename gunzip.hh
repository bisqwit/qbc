/* My tiny gzip decompressor without using zlib. - Joel Yliluoma
 * Inspired and influenced by a 13th IOCCC winner program by Ron McFarland */
/* Fun fact: Contains zero new/delete, and no STL data structures */
#include <assert.h>
namespace gunzip_ns
{
    struct PoolType { struct huffnode* ptr; unsigned short used; };

    struct huffnode
    {
        unsigned short c[2], value;

        // Allocate new huffnode in pool. Return its index.
        static unsigned Make(PoolType& pool)
        {
            auto result = ++pool.used;
            auto* node = &pool.ptr[result-1];
            node->c[0] = 0;
            node->c[1] = 0;
            return result;
        }
        // Retrieve a huffnode from pool using the index in c[side].
        huffnode& Get(const PoolType& pool, unsigned side) const
        {
            return pool.ptr[ c[side] - 1 ];
        }
        // Create a huffman tree for num_codes, with given lengths.
        // The tree will be put in c[which]. c[which^1] will not be touched.
        void Create(unsigned which, unsigned num_codes,
                    const unsigned short lengths[],
                    PoolType& pool)
        {
            c[which] = 0;
            unsigned count[17] = { 0 }, offs[17] = { 0 };
            for(unsigned a = 0; a < num_codes; ++a) count[lengths[a]] += 1;
            for(unsigned a = 0; a < 16; a++)
                offs[a + 1] = (offs[a] + count[a]) * 2u;
            for(unsigned value = 0; value < num_codes; ++value)
            {
                // length = how many bits to use for encoding this value
                if(unsigned length = lengths[value])
                {
                    auto *pivot = &c[which];
                    unsigned q  = offs[lengths[value]]++;
                    while(length--)
                    {
                        if(!*pivot) *pivot = Make(pool);
                        pivot = &pool.ptr[*pivot-1].c[ (q >> length) & 1 ];
                    }
                    *pivot = Make(pool);
                    pool.ptr[*pivot-1].value = value;
                }
            }
        }
    };

    template<typename InputIterator, typename OutputIterator>
    struct gunzip
    {
    private:
        // Bit-by-bit input routines
        unsigned GetBits(unsigned l)
        {
            if(!l) return 0;
            for (; bits_cached < l; bits_cached += 8)
            {
                bit_cache |= ((unsigned char)*input++) << bits_cached;
            }
            unsigned w = bit_cache % (1u << l);
            bit_cache  >>= l;
            bits_cached -= l;
            return w;
        }

        // Output routine. Also updates the window for backward references.
        void Put(unsigned char l)
        {
            *output++ = l;
            Window[WindowHead++ % sizeof(Window)] = l;
        }

        // Function for reading a huffman-encoded value from bitstream.
        unsigned Read(const huffnode& node, unsigned which, const PoolType& pool)
        {
            const auto& node2 = node.Get(pool, which);
            return node2.c[1] ? Read(node2, GetBits(1), pool) : node2.value;
        }

        void UnpackWith(const huffnode& cur_tables, const PoolType& pool)
        {
            unsigned L,D;
            while((D = Read(cur_tables, 0, pool)) != 256) // 256=end
                if(D < 256)
                    Put(D); // 0..255: literal byte
                else // 257..287: backwards reference
                {
                    D -= 257;
                    L = lbase[D] + GetBits(lbits[D]); // length
                    D = Read(cur_tables, 1, pool);
                    D = dbase[D] + GetBits(dbits[D]); // distance
                    unsigned offs = WindowHead - D;
                    do Put(Window[offs++ % sizeof(Window)]); while(--L);
                }
        }

        unsigned char Window[32768u];
        unsigned WindowHead;

        unsigned short lbase[32], lbits[32], dbase[32], dbits[32], order[32];

        unsigned long bit_cache;
        unsigned bits_cached;

        InputIterator input;
        OutputIterator output;
    public:
        gunzip(InputIterator&& i, OutputIterator&& o)
            : input(std::forward<InputIterator>(i)),
              output(std::forward<OutputIterator>(o))
        {
            // Create width tables for unpacking. They are really compile-time
            // constants, but for fun I generate them at runtime. The tables are
            // all set and initialized to 32 elements, though somewhat less is used.
            for(unsigned L=3, D=1, a=0; a<32; ++a)
            {
                if(L == 259) L = 258; // Note: 258 = irregular
                // Length codes: base + number of bits (0-28)
                lbase[a] = L; lbits[a] = (a-8) < 20 ? a/4-1 : 0;  L += 1 << lbits[a];
                // Distance codes: base + number of bits (0-29)
                dbase[a] = D; dbits[a] = (a > 3     ? a/2-1 : 0); D += 1 << dbits[a];
                // Order of lengths for dynamic block decoding (0-19)
                order[a] = a<4 ? (a+16)%19 : (a&1) ? (19-a)/2 : (6 + a/2);
            }
        }

        void Gunzip()
        {
            bit_cache = 0; bits_cached = 0; WindowHead = 0;

            // Read stream header
            unsigned header = GetBits(16);
            // ^ Read deflate header: method[4] ; winsize[4] ; checksum[8]
            if(header == 0x8B1F) // Is it actually a gzip header?
            {
                GetBits(8); // Yes, ignore compression format
                unsigned o = GetBits(8); // Get flags
                GetBits(24); // MTIME (3 of 4)
                GetBits(24); // MTIME (1 of 4), XFL and OS
                if(o&4) // Skip extra fields as indicated by FEXTRA
                    for(unsigned q = GetBits(16); q--; GetBits(8));
                if(o&8)  while(GetBits(8)) {} // NAME: Skip filename if FNAME was present
                if(o&16) while(GetBits(8)) {} // COMMENT: Skip comment if FCOMMENT was present
                if(o&2)  GetBits(16);         // HCRC: Skip FCRC if was present
            }

            const unsigned pool1_reserved=638, pool2_reserved=1024-638;
            huffnode tables_fixed={{0,0},0}, pool[pool1_reserved+pool2_reserved];
            PoolType pool1{&pool[pool2_reserved],0}, pool2{&pool[0],0};

            unsigned short lengths[288+32];
            for(bool last=false; !last; )
            {
                last = GetBits(1);
                // Read compressed blocks
                switch(GetBits(2))
                {
                case 0: // copy stored block data
                    GetBits(bits_cached%8); // Go to byte boundary (discard a few bits)
                    for(unsigned a=GetBits(16), b=GetBits(16); a--; b=b) Put(GetBits(8));
                    /* Note: a-- and ++b produce the same outcome. Either var is redundant.*/
                    break;
                case 1: // fixed block
                    if(!tables_fixed.c[0])
                    {
                        // Create fixed tables. Could well be compile-time constant.
                        // 9 for 144-255, 7 for 256-279, 8 for 0-143 and 280-287
                        // 0-8F = 8, 90-FF = 9, 100-117 = 7, 118-11F = 8, 120-13F = 5
                        for(unsigned a=0; a<144; ++a)   lengths[a+0]   = 8;
                        for(unsigned a=0; a<112; ++a)   lengths[a+144] = 9;
                        for(unsigned a=0; a<24; ++a)    lengths[a+256] = 7;
                        for(unsigned a=0; a<8; ++a)     lengths[a+280] = 8;
                        tables_fixed.Create(0, 288, lengths, pool1);
                        for(unsigned a=0; a<32; ++a)    lengths[a+0] = 5;
                        tables_fixed.Create(1, 32,  lengths, pool1);
                        assert(pool1.used == pool1_reserved);
                        // pool1 has always 638 elements. Maybe coincidentally same as (288+32-1)*2
                    }
                    UnpackWith(tables_fixed, pool1);
                    break;
                case 2: // dynamic block
                    unsigned nlen = GetBits(5) + 257; // 257..288
                    unsigned ndist = GetBits(5) + 1; // 1..32
                    unsigned ncode = GetBits(4) + 4; // 4..19
                    assert(nlen+ndist <= 288+32);
                    for(unsigned a=0; a<19; ++a) lengths[order[a]] = a<ncode ? GetBits(3) : 0;
                    huffnode tables; pool2.used = 0;
                    tables.Create(0, 19, lengths, pool2); // length-lengths
                    assert(pool2.used <= pool2_reserved);
                    //printf("pool2 size %u\n", pool2.used);
                    for(unsigned prev_lencode=0, a=0; a < nlen + ndist; )
                    {
                        unsigned b = a+1, lencode = Read(tables, 0, pool2);
                        switch(lencode)
                        {
                            case 16: b +=  2+GetBits(2); lencode = prev_lencode; break;
                            case 17: b +=  2+GetBits(3); lencode = 0; break;
                            case 18: b += 10+GetBits(7); lencode = 0; break;
                            default: prev_lencode = lencode;
                        }
                        assert(b <= nlen+ndist);
                        while(a < b) lengths[a++] = lencode;
                    }
                    pool2.used = 0;
                    tables.Create(0, nlen,  lengths,      pool2);
                    tables.Create(1, ndist, lengths+nlen, pool2);
                    assert(pool2.used <= pool2_reserved);
                    //printf("pool2 size %u\n", pool2.used);
                    UnpackWith(tables, pool2);
                }
            }
            // Note: after this, may come a checksum, and a trailer. Ignoring them.
        }
    };
}

template<typename InputIterator, typename OutputIterator>
void Gunzip(InputIterator&& i, OutputIterator&& o)
{
    gunzip_ns::gunzip<InputIterator,OutputIterator>
        c( std::forward<InputIterator>(i),
           std::forward<OutputIterator>(o) );
    c.Gunzip();
}
