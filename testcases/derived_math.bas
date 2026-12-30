DEFDBL A-Z
FUNCTION ARCSIN (x)   'Inverse Sine           
    ARCSIN = ATN(x / SQR(1 - (x * x)))
END FUNCTION 

FUNCTION ARCCOS (x) ' Inverse Cosine
    ARCCOS = (2 * ATN(1)) - ATN(x / SQR(1 - x * x))
END FUNCTION

FUNCTION SINH (x)  ' Hyperbolic Sine 
    SINH = (EXP(x) - EXP(-x)) / 2
END FUNCTION  

FUNCTION COSH (x)  ' Hyperbolic CoSine 
    COSH = (EXP(x) + EXP(-x)) / 2
END FUNCTION  

FUNCTION TANH (x)  ' Hyperbolic Tangent or SINH(x) / COSH(x)
     TANH = (EXP(2 * x) - 1) / (EXP(2 * x) + 1) 
END FUNCTION  

FUNCTION ARCSINH (x)  ' Inverse Hyperbolic Sine 
    ARCSINH = LOG(x + SQR(x * x + 1)) 
END FUNCTION  

FUNCTION ARCCOSH (x)  ' Inverse Hyperbolic CoSine 
    ARCCOSH = LOG(x + SQR(x * x - 1)) 
END FUNCTION  

FUNCTION ARCTANH (x)  ' Inverse Hyperbolic Tangent 
    ARCTANH = LOG((1 + x) / (1 - x)) / 2
END FUNCTION 

PRINT ARCTANH(CDBL(TIMER))
