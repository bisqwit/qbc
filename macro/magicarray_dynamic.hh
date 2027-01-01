//$TOKEN        $DYNAMIC

#include "macro/dynarray.hh"
#include "macro/magicarray.hh"

    template<typename T, unsigned numdims>
    class Magic_DynWrapper: public MagicBase<T>
    {
    public:
        Magic_DynWrapper(B_DYNARRAY<T,numdims>& d) : data(d) { }

        inline ~Magic_DynWrapper() {}

        std::pair<T*,std::size_t> Storage() override { return {data.container.data(),data.container.size()}; }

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
            if(indexes.end() - indexes.begin() != numdims) [[unlikely]] B_ERROR_ARGS(9,numdims); // subscript out of range
            for(int index: indexes)
            {
                std::size_t offs = index - data.begin[which_index]; // unsigned result
                if(which_index != 0) offs *= data.factor[which_index-1];
                start += offs;
                ++which_index;
            }
            if(start >= data.container.size()) [[unlikely]] B_ERROR_ARGS(9,start); // subscript out of range
            return data.container[start];
        }

        virtual const T& Index(std::initializer_list<long>&& indexes) const
        {
            std::size_t start       = 0;
            unsigned    which_index = 0;
            if(indexes.end() - indexes.begin() != numdims) [[unlikely]] B_ERROR_ARGS(9,numdims); // subscript out of range
            for(int index: indexes)
            {
                std::size_t offs = index - data.begin[which_index]; // unsigned result
                if(which_index != 0) offs *= data.factor[which_index-1];
                start += offs;
                ++which_index;
            }
            if(start >= data.container.size()) [[unlikely]] B_ERROR_ARGS(9,start); // subscript out of range
            return data.container[start];
        }
    private:
        B_DYNARRAY<T,numdims>& data;
    };

    template<typename T, unsigned numdims>
    inline std::unique_ptr<MagicBase<T>> B_DynamicMagic(B_DYNARRAY<T,numdims>& data)
    {
        return std::make_unique<Magic_DynWrapper<T,numdims>>(data);
    }
