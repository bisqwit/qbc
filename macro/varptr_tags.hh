    enum { VARPTR_TAG_BYTE=1, VARPTR_TAG_INT=2, VARPTR_TAG_STR=3,
           VARPTR_TAG_SGN=4, VARPTR_TAG_FLT=6, VARPTR_TAG_DBL=8, VARPTR_TAG_LNG=20,
           VARPTR_TAG_OFFS=5,
           VARPTR_TAG_UBYTE=129, VARPTR_TAG_UINT=130, VARPTR_TAG_ULONG=148, VARPTR_TAG_UOFFS=133,
           VARPTR_LENGTH = (1 + (sizeof(unsigned long)))
         };
    /* QB64 uses INT64=5, FLOAT=6, BIT=64+n , but for now we don't support them */
