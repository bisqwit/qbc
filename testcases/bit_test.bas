TYPE typetest
    a AS INTEGER
    group1a AS _BIT
    group1b AS _BIT*2
    group1c AS _UNSIGNED _BIT*3
    group1d AS _UNSIGNED _BIT*32
    b AS DOUBLE
    group2a AS _BIT
    group2b AS _BIT*2
    group2c AS _UNSIGNED _BIT*3
    group2d AS _UNSIGNED _BIT*32
END TYPE

DIM typedvar AS typetest
typedvar.a = 1
typedvar.group1a = 0
typedvar.group1b = 1
typedvar.group1c = 4
typedvar.group1d = &H7FFF
typedvar.b = 1
typedvar.group2a = 0
typedvar.group2b = 1
typedvar.group2c = 4
typedvar.group2d = &H7FFF

DIM bitarray(0 TO 63) AS _UNSIGNED _BIT
DIM bitarray2(0 TO 63) AS _UNSIGNED _BIT*4

bitarray(4) = 10
bitarray2(0) = 1

DIM singlebitvariable AS _BIT*16


singlebitvariable = &H7FFF
