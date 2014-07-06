/* My tiny gzip decompressor without using zlib. - Joel Yliluoma
 * Inspired and influenced by a 13th IOCCC winner program by Ron McFarland */
template<typename InputIterator, typename OutputIterator>
struct gunzip
{
private:
    // Huffman tree.
    struct huffnode
    {
        huffnode* c[2] = {nullptr,nullptr};
        unsigned l=0;

        huffnode() {}
        ~huffnode() { delete c[0]; delete c[1]; }
        huffnode(const huffnode&) = delete;
        huffnode& operator=(const huffnode&) = delete;

        void Create(unsigned which, unsigned codes, const unsigned short lens[])
        {
            if(c[which]) { delete c[which]; c[which] = nullptr; }
            unsigned count[17] = { 0 }, offs[17] = { 0 };
            for (unsigned a = 0; a < codes; ++a) count[lens[a]] += 1;
            for (unsigned a = 0; a < 16; a++)
                offs[a + 1] = (offs[a] + count[a]) * 2u;
            for (unsigned value=0; value<codes; value++)
                if (unsigned length = lens[value])
                {
                    huffnode **e = &c[which];
                    unsigned q = offs[lens[value]]++;
                    while(length--)
                    {
                        if(!*e) *e = new huffnode;
                        e = &(*e)->c[ (q >> length) & 1 ];
                    }
                    *e = new huffnode;
                    (*e)->l = value;
                }
        }
    };
    huffnode* getnode(const huffnode& node, unsigned which)
    {
        return node.c[which];
    }

    // Function for reading a huffman-encoded value from bitstream.
    unsigned Read(const huffnode* i)
    {
        while(getnode(*i, 1)) i = getnode(*i, GetBits(1));
        return i->l;
    }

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
    };

    void UnpackWith(const huffnode& cur_tables)
    {
        unsigned L,D;
        while((D = Read(getnode(cur_tables, 0))) != 256) // 256=end
            if(D < 256)
                Put(D); // 0..255: literal byte
            else // 257..287: backwards reference
            {
                D -= 257;
                L = lbase[D] + GetBits(lbits[D]); // length
                D = Read(getnode(cur_tables, 1));
                D = dbase[D] + GetBits(dbits[D]); // distance
                unsigned offs = WindowHead - D;
                do Put(Window[offs++ % sizeof(Window)]); while(--L);
            }
    }

    unsigned short lbase[32], lbits[32], dbase[32], dbits[32], order[32];

    unsigned long bit_cache;
    unsigned bits_cached;

    unsigned WindowHead;
    unsigned char Window[32768u];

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
    gunzip(const gunzip&) = delete;
    gunzip& operator=(const gunzip&) = delete;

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

        huffnode tables_fixed;
        unsigned short lens[288+32];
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
                if(!getnode(tables_fixed, 0))
                {
                    // Create fixed block. This table could well be compile-time constant.
                    for(unsigned a=0; a<288; ++a) lens[a] = 8 + (a>143) - (a>>8) * (1+(a<280));
                    for(unsigned a=0; a<32; ++a) lens[a+288] = 5;
                    tables_fixed.Create(0, 288, lens);
                    tables_fixed.Create(1, 32,  lens+288);
                }
                UnpackWith(tables_fixed);
                break;
            case 2: // dynamic block
                huffnode tables;
                unsigned nlen = GetBits(5) + 257; // 257..288
                unsigned ndist = GetBits(5) + 1; // 1..32
                unsigned ncode = GetBits(4) + 4; // 4..19
                for(unsigned a=0; a<19; ++a) lens[order[a]] = a<ncode ? GetBits(3) : 0;
                tables.Create(0, 19, lens); // length-lengths
                for(unsigned prev_lencode=0, a=0; a < nlen + ndist; )
                {
                    unsigned b = a+1, lencode = Read(getnode(tables, 0));
                    switch(lencode)
                    {
                        case 16: b +=  2+GetBits(2); lencode = prev_lencode; break;
                        case 17: b +=  2+GetBits(3); lencode = 0; break;
                        case 18: b += 10+GetBits(7); lencode = 0; break;
                        default: prev_lencode = lencode;
                    }
                    while(a < b) lens[a++] = lencode;
                }
                tables.Create(0, nlen,  lens);
                tables.Create(1, ndist, lens+nlen);
                UnpackWith(tables);
            }
        }
        // Note: after this, may come a checksum, and a trailer. Ignoring them.
    }
};

template<typename InputIterator, typename OutputIterator>
void Gunzip(InputIterator&& i, OutputIterator&& o)
{
    gunzip<InputIterator,OutputIterator> c( std::forward<InputIterator>(i),
                                            std::forward<OutputIterator>(o) );
    c.Gunzip();
}
