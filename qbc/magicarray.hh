#ifndef bqtQBlibMagicArrayHH
#define bqtQBlibMagicArrayHH

#include <memory>
#include <initializer_list>

#include "qblib.hh"
#include "error.hh"

/* Magical arrays are arrays that have the following properties:
 * They are arrays and they have a type.
 *
 *
 * Any other aspects are runtime variants:
 *
 *   Number of dimensions?
 *   Initialized by a static array?
 *   Initialized by a dynamic array?
 *   Initialized by another magic array? - Not supported by QB
 *   Minimums and maximums on each dimension
 *
 *   REDIM is not allowed on a magic array, so at least there's that.
 *   But ERASE is.
 */

template<unsigned N>
struct BAS_MAGICARRAY_SIZETAG { };

template<typename T>
class BAS_MAGICARRAY
{
    class MagicBase
    {
    public:
        virtual ~MagicBase() { }
        virtual void Erase() = 0;
        virtual int Lbound(int which_index) const = 0;
        virtual int Ubound(int which_index) const = 0;

        virtual T& Index(std::initializer_list<long>&& indexes) = 0;
        virtual const T& Index(std::initializer_list<long>&& indexes) const = 0;
    };

    template<unsigned numdims>
    class DynWrapper: public MagicBase
    {
    public:
        DynWrapper(BAS_DYNARRAY<T,numdims>& d) : data(d) { }

        inline ~DynWrapper() {}

        virtual void Erase()
        {
            data.Erase();
        }

        virtual int Lbound(int which_index) const
        {
            return data.Lbound(which_index);
        }
        virtual int Ubound(int which_index) const
        {
            return data.Ubound(which_index);
        }

        virtual T& Index(std::initializer_list<long>&& indexes)
        {
            std::size_t start       = 0;
            unsigned    which_index = 0;
            if(unlikely(indexes.end() - indexes.begin() != numdims)) B_ERROR(9); // subscript out of range
            for(int index: indexes)
            {
                std::size_t offs = index - data.begin[which_index]; // unsigned result
                if(which_index != 0) offs *= data.factor[which_index-1];
                start += offs;
                ++which_index;
            }
            if(unlikely(start >= data.container.size())) B_ERROR(9); // subscript out of range
            return data.container[start];
        }

        virtual const T& Index(std::initializer_list<long>&& indexes) const
        {
            std::size_t start       = 0;
            unsigned    which_index = 0;
            if(unlikely(indexes.end() - indexes.begin() != numdims)) B_ERROR(9); // subscript out of range
            for(int index: indexes)
            {
                std::size_t offs = index - data.begin[which_index]; // unsigned result
                if(which_index != 0) offs *= data.factor[which_index-1];
                start += offs;
                ++which_index;
            }
            if(unlikely(start >= data.container.size())) B_ERROR(9); // subscript out of range
            return data.container[start];
        }
    private:
        BAS_DYNARRAY<T,numdims>& data;
    };

    template<unsigned numdims>
    class StaticWrapper: public MagicBase
    {
    public:
        template<typename... U>
        StaticWrapper(T* d, U... dimensions) : data(d)
        {
            totalsize = InitDimensions(0, dimensions...);
        }

        inline ~StaticWrapper() {}

        virtual void Erase()
        {
            for(std::size_t a=0; a<totalsize; ++a) data[a] = T();
        }

        virtual int Lbound(int which_index) const
        {
            std::size_t i = which_index - 1; // unsigned result
            if(unlikely(i >= numdims)) B_ERROR(9); // subscript out of range
            return begin[i];
        }
        virtual int Ubound(int which_index) const
        {
            std::size_t i = which_index - 1; // unsigned result
            if(unlikely(i >= numdims)) B_ERROR(9); // subscript out of range
            //fprintf(stderr, "STATIC Begin[%u]=%X, length[%u]=%X, Ubound=%X\n", int(i),int(begin[i]),int(i),int(length[i]),int(begin[i]+length[i]-1));
            return begin[i] + length[i] - 1;
        }

        virtual T& Index(std::initializer_list<long>&& indexes)
        {
            std::size_t start       = 0;
            unsigned    which_index = 0;
            for(int index: indexes)
            {
                std::size_t offs = index - begin[which_index]; // unsigned result
                if(which_index != 0) offs *= factor[which_index-1];
                start += offs;
                ++which_index;
            }
            if(unlikely(which_index != numdims || start >= totalsize)) B_ERROR(9); // subscript out of range
            return data[start];
        }

        virtual const T& Index(std::initializer_list<long>&& indexes) const
        {
            std::size_t start       = 0;
            unsigned    which_index = 0;
            for(int index: indexes)
            {
                std::size_t offs = index - begin[which_index]; // unsigned result
                if(which_index != 0) offs *= factor[which_index-1];
                start += offs;
                ++which_index;
            }
            if(unlikely(which_index != numdims || start >= totalsize)) B_ERROR(9); // subscript out of range
            return data[start];
        }

    private:
        static inline std::size_t InitDimensions(unsigned)
        {
            return 1;
        }

        template<typename... U>
        inline std::size_t InitDimensions(unsigned which_index, int min, std::size_t width, U... dimensions)
        {
            length[which_index] = width;
            begin[which_index]  = min;
            if(which_index == 1)
                factor[which_index-1] = length[which_index-1];
            else if(which_index > 0)
                factor[which_index-1] = factor[which_index-2] * length[which_index-1];
            return width * InitDimensions(which_index+1, dimensions...);
        }
    private:
        T* data;
        std::size_t length[numdims];
        std::size_t factor[numdims > 1 ? numdims-1 : 1];
        int         begin[numdims];
        std::size_t totalsize;
    };

public:
    // Initializing with a static array:
    template<unsigned N, typename... U>
    BAS_MAGICARRAY(T* data, BAS_MAGICARRAY_SIZETAG<N>, U... dimensions)
        : impl( std::make_shared<StaticWrapper<N>>(data, dimensions...) )
    {
    }

    // Initializing with a dynamic array:
    template<unsigned numdims>
    BAS_MAGICARRAY(BAS_DYNARRAY<T,numdims>& data)
        : impl( std::make_shared<DynWrapper<numdims>> (data) )
    {
    }

    // Initializing with another magic array:
    BAS_MAGICARRAY(const BAS_MAGICARRAY<T>& b)
        : impl(b.impl)
    {
    }

    T& Index(std::initializer_list<long>&& indexes)
    {
        return impl->Index( std::move(indexes) );
    }

    const T& Index(std::initializer_list<long>&& indexes) const
    {
        return impl->Index( std::move(indexes) );
    }

    void Erase()                     { impl->Erase(); }
    int Lbound(int dimindex=1) const { return impl->Lbound(dimindex); }
    int Ubound(int dimindex=1) const { return impl->Ubound(dimindex); }

    // REDIM is not permitted for parameter arrays
    // void Redim(unsigned numdims, ...);

    BAS_MAGICARRAY<T>& operator=(const BAS_MAGICARRAY<T>&) = delete;

private:
    std::shared_ptr<MagicBase> impl;
};

#endif
