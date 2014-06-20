//$TOKEN        RSET
//$STATEMENT    V=S

    void B_StmtRSET(std::string& result, const std::string& input)
    {
        std::size_t copy_length = std::min( result.size(), input.size() );
        std::size_t pad_length  = std::max( result.size(), input.size() );

        result.replace(pad_length-copy_length, copy_length, input, 0, copy_length);
        result.replace(0, pad_length-copy_length, pad_length-copy_length, ' ');
    }
