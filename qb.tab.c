/* A Bison parser, made from qb.y, by GNU bison 1.75.  */

/* Skeleton parser for Yacc-like parsing with Bison,
   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002 Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 59 Temple Place - Suite 330,
   Boston, MA 02111-1307, USA.  */

/* As a special exception, when this file is copied by Bison into a
   Bison output file, you may use that output file without restriction.
   This special exception was added by the Free Software Foundation
   in version 1.24 of Bison.  */

/* Written by Richard Stallman by simplifying the original so called
   ``semantic'' parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON	1

/* Pure parsers.  */
#define YYPURE	0

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     EQV = 258,
     IMP = 259,
     OR = 260,
     XOR = 261,
     AND = 262,
     NOT = 263,
     NOTEQUAL = 264,
     GREATEROREQUAL = 265,
     LESSOREQUAL = 266,
     MOD = 267,
     NEGATIONPRIORITY = 268,
     CRLF = 269,
     COLONCHAR = 270,
     IF = 271,
     THEN = 272,
     ELSE = 273,
     ELSEIF = 274,
     ENDIF = 275,
     SELECT = 276,
     CASE = 277,
     ENDSELECT = 278,
     IS = 279,
     WEND = 280,
     DO = 281,
     LOOP = 282,
     UNTIL = 283,
     WHILE = 284,
     EXITDO = 285,
     DOWHILE = 286,
     DOUNTIL = 287,
     LOOPWHILE = 288,
     LOOPUNTIL = 289,
     SUB = 290,
     ENDSUB = 291,
     EXITSUB = 292,
     DECLARESUB = 293,
     FUNCTION = 294,
     ENDFUNCTION = 295,
     EXITFUNCTION = 296,
     DECLAREFUNCTION = 297,
     CALL = 298,
     FOR = 299,
     TO = 300,
     STEP = 301,
     NEXT = 302,
     EXITFOR = 303,
     GOTO = 304,
     GOSUB = 305,
     RETURN = 306,
     END = 307,
     LET = 308,
     NUMBER = 309,
     STRING = 310,
     IDENTIFIER = 311,
     FUNCTIONNAME = 312,
     SUBNAME = 313,
     CONSTNAME = 314,
     PRINT = 315,
     USING = 316,
     FILENUM = 317,
     LPRINT = 318,
     DEFINT = 319,
     DEFSNG = 320,
     DEFDBL = 321,
     DEFSTR = 322,
     DEFLNG = 323,
     INTEGER = 324,
     SINGLE = 325,
     DOUBLE = 326,
     LONG = 327,
     AS = 328,
     TYPE = 329,
     ENDTYPE = 330,
     DIM = 331,
     SHARED = 332,
     CONST = 333
   };
#endif
#define EQV 258
#define IMP 259
#define OR 260
#define XOR 261
#define AND 262
#define NOT 263
#define NOTEQUAL 264
#define GREATEROREQUAL 265
#define LESSOREQUAL 266
#define MOD 267
#define NEGATIONPRIORITY 268
#define CRLF 269
#define COLONCHAR 270
#define IF 271
#define THEN 272
#define ELSE 273
#define ELSEIF 274
#define ENDIF 275
#define SELECT 276
#define CASE 277
#define ENDSELECT 278
#define IS 279
#define WEND 280
#define DO 281
#define LOOP 282
#define UNTIL 283
#define WHILE 284
#define EXITDO 285
#define DOWHILE 286
#define DOUNTIL 287
#define LOOPWHILE 288
#define LOOPUNTIL 289
#define SUB 290
#define ENDSUB 291
#define EXITSUB 292
#define DECLARESUB 293
#define FUNCTION 294
#define ENDFUNCTION 295
#define EXITFUNCTION 296
#define DECLAREFUNCTION 297
#define CALL 298
#define FOR 299
#define TO 300
#define STEP 301
#define NEXT 302
#define EXITFOR 303
#define GOTO 304
#define GOSUB 305
#define RETURN 306
#define END 307
#define LET 308
#define NUMBER 309
#define STRING 310
#define IDENTIFIER 311
#define FUNCTIONNAME 312
#define SUBNAME 313
#define CONSTNAME 314
#define PRINT 315
#define USING 316
#define FILENUM 317
#define LPRINT 318
#define DEFINT 319
#define DEFSNG 320
#define DEFDBL 321
#define DEFSTR 322
#define DEFLNG 323
#define INTEGER 324
#define SINGLE 325
#define DOUBLE 326
#define LONG 327
#define AS 328
#define TYPE 329
#define ENDTYPE 330
#define DIM 331
#define SHARED 332
#define CONST 333




/* Copy the first part of user declarations.  */
#line 1 "qb.y"

/* C declarations */

#define YYDEBUG 1
#define YYERROR_VERBOSE 1



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

#ifndef YYSTYPE
typedef int yystype;
# define YYSTYPE yystype
# define YYSTYPE_IS_TRIVIAL 1
#endif

#ifndef YYLTYPE
typedef struct yyltype
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
} yyltype;
# define YYLTYPE yyltype
# define YYLTYPE_IS_TRIVIAL 1
#endif

/* Copy the second part of user declarations.  */


/* Line 213 of /usr/share/bison/yacc.c.  */
#line 257 "qb.tab.c"

#if ! defined (yyoverflow) || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# if YYSTACK_USE_ALLOCA
#  define YYSTACK_ALLOC alloca
# else
#  ifndef YYSTACK_USE_ALLOCA
#   if defined (alloca) || defined (_ALLOCA_H)
#    define YYSTACK_ALLOC alloca
#   else
#    ifdef __GNUC__
#     define YYSTACK_ALLOC __builtin_alloca
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning. */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
# else
#  if defined (__STDC__) || defined (__cplusplus)
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   define YYSIZE_T size_t
#  endif
#  define YYSTACK_ALLOC malloc
#  define YYSTACK_FREE free
# endif
#endif /* ! defined (yyoverflow) || YYERROR_VERBOSE */


#if (! defined (yyoverflow) \
     && (! defined (__cplusplus) \
	 || (YYLTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  short yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAX (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (short) + sizeof (YYSTYPE))				\
      + YYSTACK_GAP_MAX)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  register YYSIZE_T yyi;		\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];	\
	}					\
      while (0)
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAX;	\
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (0)

#endif

#if defined (__STDC__) || defined (__cplusplus)
   typedef signed char yysigned_char;
#else
   typedef short yysigned_char;
#endif

/* YYFINAL -- State number of the termination state. */
#define YYFINAL  3
#define YYLAST   904

/* YYNTOKENS -- Number of terminals. */
#define YYNTOKENS  92
/* YYNNTS -- Number of nonterminals. */
#define YYNNTS  72
/* YYNRULES -- Number of rules. */
#define YYNRULES  203
/* YYNRULES -- Number of states. */
#define YYNSTATES  396

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   333

#define YYTRANSLATE(X) \
  ((unsigned)(X) <= YYMAXUTOK ? yytranslate[X] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const unsigned char yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      88,    89,    19,    15,    90,    16,     2,    20,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    91,
       9,    11,    10,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,    18,     2,    22,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,    12,    13,    14,    17,    21,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,    82,    83,
      84,    85,    86,    87
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const unsigned short yyprhs[] =
{
       0,     0,     3,     5,     8,     9,    11,    13,    15,    17,
      19,    21,    23,    25,    27,    31,    34,    35,    43,    51,
      56,    61,    65,    67,    71,    73,    80,    83,    85,    88,
      90,    96,   100,   104,   108,   112,   116,   120,   124,   126,
     130,   132,   138,   140,   142,   144,   146,   148,   150,   154,
     156,   158,   159,   166,   172,   178,   183,   185,   187,   192,
     198,   204,   210,   216,   222,   233,   240,   246,   247,   250,
     253,   256,   258,   260,   262,   264,   266,   274,   281,   285,
     286,   291,   297,   303,   309,   315,   321,   332,   339,   345,
     346,   348,   349,   352,   354,   357,   358,   360,   364,   368,
     372,   376,   380,   384,   388,   390,   394,   396,   399,   401,
     403,   405,   408,   410,   413,   416,   419,   422,   424,   426,
     428,   430,   432,   434,   436,   438,   440,   444,   447,   453,
     456,   458,   459,   463,   465,   470,   473,   476,   481,   483,
     487,   490,   494,   497,   499,   500,   504,   507,   511,   513,
     520,   525,   529,   531,   535,   537,   541,   543,   545,   547,
     549,   553,   557,   561,   565,   569,   572,   576,   580,   584,
     588,   592,   596,   600,   604,   608,   612,   616,   620,   624,
     627,   631,   633,   635,   637,   639,   641,   643,   645,   650,
     652,   656,   658,   663,   665,   667,   669,   671,   673,   675,
     677,   679,   681,   683
};

/* YYRHS -- A `-1'-separated list of the rules' RHS. */
static const short yyrhs[] =
{
      93,     0,    -1,    94,    -1,    94,    95,    -1,    -1,    97,
      -1,    98,    -1,    99,    -1,   100,    -1,   103,    -1,   107,
      -1,   110,    -1,   121,    -1,    23,    -1,    88,   101,    89,
      -1,    88,    89,    -1,    -1,    44,    67,    96,    23,   130,
      45,    23,    -1,    48,    66,    96,    23,   130,    49,    23,
      -1,    47,   162,    96,    23,    -1,    51,   163,    96,    23,
      -1,   101,    90,   102,    -1,   102,    -1,    65,    82,   160,
      -1,    65,    -1,    83,    65,    23,   104,    84,    23,    -1,
     104,   105,    -1,   105,    -1,   106,    23,    -1,    23,    -1,
     106,    90,    65,    82,   160,    -1,    65,    82,   160,    -1,
      73,   108,    23,    -1,    74,   108,    23,    -1,    75,   108,
      23,    -1,    76,   108,    23,    -1,    77,   108,    23,    -1,
     108,    90,   109,    -1,   109,    -1,   154,    16,   154,    -1,
     154,    -1,    87,    65,    11,   153,    23,    -1,   137,    -1,
     114,    -1,   117,    -1,   116,    -1,   118,    -1,   119,    -1,
     112,    24,   111,    -1,   111,    -1,   112,    -1,    -1,    25,
     151,    26,   115,    27,   115,    -1,    25,   151,    26,    27,
     115,    -1,    25,   151,    26,   115,    27,    -1,    25,   151,
      26,   115,    -1,    63,    -1,   112,    -1,    35,    24,   113,
      36,    -1,    40,   151,    24,   113,    36,    -1,    41,   151,
      24,   113,    36,    -1,    35,    24,   113,    42,   151,    -1,
      35,    24,   113,    43,   151,    -1,    38,   151,    24,   113,
      34,    -1,    53,   159,    11,   150,    54,   150,   132,    24,
     113,    56,    -1,    30,    31,   153,    24,   120,    32,    -1,
     120,    31,   134,    24,   113,    -1,    -1,   122,   135,    -1,
     137,   135,    -1,   114,   135,    -1,   123,    -1,   126,    -1,
     125,    -1,   127,    -1,   128,    -1,    25,   151,    26,    23,
     130,   124,    29,    -1,    28,   151,    26,   135,   130,   124,
      -1,    27,   135,   130,    -1,    -1,    35,   135,   130,    36,
      -1,    40,   151,   135,   130,    36,    -1,    41,   151,   135,
     130,    36,    -1,    35,   135,   130,    42,   151,    -1,    35,
     135,   130,    43,   151,    -1,    38,   151,   135,   130,    34,
      -1,    53,   159,    11,   150,    54,   150,   132,   135,   130,
      56,    -1,    30,    31,   153,   135,   129,    32,    -1,   129,
      31,   134,   135,   130,    -1,    -1,   131,    -1,    -1,   131,
     121,    -1,   121,    -1,    55,   150,    -1,    -1,    27,    -1,
      33,    10,   153,    -1,    33,     9,   153,    -1,    33,    11,
     153,    -1,    33,    14,   153,    -1,    33,    13,   153,    -1,
      33,    12,   153,    -1,   153,    54,   153,    -1,   153,    -1,
     134,    90,   133,    -1,   133,    -1,   135,   136,    -1,   136,
      -1,    24,    -1,    23,    -1,    62,   138,    -1,   138,    -1,
      58,   155,    -1,    59,   155,    -1,    58,    63,    -1,    59,
      63,    -1,    60,    -1,    39,    -1,    57,    -1,    46,    -1,
      50,    -1,    61,    -1,   139,    -1,   142,    -1,   145,    -1,
     159,    11,   153,    -1,    67,   140,    -1,    52,    67,    88,
     140,    89,    -1,    52,    67,    -1,   141,    -1,    -1,   141,
      90,   153,    -1,   153,    -1,    69,    71,    90,   143,    -1,
      69,   143,    -1,    72,   143,    -1,    70,   152,    91,   144,
      -1,   144,    -1,   144,    91,   153,    -1,   144,    91,    -1,
     144,    90,   153,    -1,   144,    90,    -1,   153,    -1,    -1,
      85,    86,   146,    -1,    85,   146,    -1,   146,    90,   147,
      -1,   147,    -1,    65,    88,   148,    89,    82,   160,    -1,
      65,    88,   148,    89,    -1,    65,    82,   160,    -1,    65,
      -1,   148,    90,   149,    -1,   149,    -1,   150,    54,   150,
      -1,   150,    -1,   153,    -1,   153,    -1,   153,    -1,   153,
       4,   153,    -1,   153,     3,   153,    -1,   153,     6,   153,
      -1,   153,     5,   153,    -1,   153,     7,   153,    -1,     8,
     153,    -1,   153,    10,   153,    -1,   153,     9,   153,    -1,
     153,    11,   153,    -1,   153,    14,   153,    -1,   153,    13,
     153,    -1,   153,    12,   153,    -1,   153,    15,   153,    -1,
     153,    16,   153,    -1,   153,    17,   153,    -1,   153,    18,
     153,    -1,   153,    20,   153,    -1,   153,    19,   153,    -1,
     153,    22,   153,    -1,    16,   153,    -1,    88,   153,    89,
      -1,   158,    -1,   156,    -1,    63,    -1,    64,    -1,    68,
      -1,    65,    -1,    65,    -1,    66,    88,   141,    89,    -1,
      66,    -1,   157,    90,   150,    -1,   150,    -1,    65,    88,
     157,    89,    -1,    65,    -1,   158,    -1,    78,    -1,    79,
      -1,    80,    -1,    64,    -1,    81,    -1,   161,    -1,    65,
      -1,    65,    -1,    65,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const unsigned short yyrline[] =
{
       0,    60,    60,    64,    66,    69,    71,    72,    73,    74,
      75,    76,    77,    78,    81,    83,    84,    86,    90,    93,
      96,    99,   101,   103,   105,   109,   112,   114,   116,   118,
     120,   122,   125,   127,   128,   129,   130,   132,   134,   136,
     138,   141,   146,   148,   149,   150,   151,   152,   154,   156,
     158,   160,   163,   165,   166,   167,   169,   171,   173,   175,
     176,   177,   178,   180,   183,   186,   189,   191,   194,   196,
     197,   199,   201,   202,   203,   204,   206,   209,   211,   212,
     214,   216,   217,   218,   219,   221,   224,   227,   230,   232,
     235,   237,   239,   241,   244,   246,   248,   250,   251,   252,
     253,   254,   255,   256,   257,   259,   261,   264,   266,   268,
     270,   281,   283,   284,   285,   286,   287,   288,   289,   290,
     291,   292,   293,   294,   295,   296,   299,   303,   305,   306,
     308,   310,   312,   314,   317,   319,   320,   322,   324,   326,
     328,   329,   330,   331,   332,   335,   337,   339,   341,   343,
     345,   346,   347,   349,   351,   353,   355,   358,   361,   364,
     368,   370,   371,   372,   373,   374,   376,   377,   378,   379,
     380,   381,   383,   384,   385,   386,   387,   388,   389,   391,
     393,   394,   395,   396,   397,   398,   401,   404,   408,   410,
     413,   415,   417,   419,   422,   426,   428,   429,   430,   431,
     432,   434,   437,   441
};
#endif

#if YYDEBUG || YYERROR_VERBOSE
/* YYTNME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals. */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "EQV", "IMP", "OR", "XOR", "AND", "NOT", 
  "'<'", "'>'", "'='", "NOTEQUAL", "GREATEROREQUAL", "LESSOREQUAL", "'+'", 
  "'-'", "MOD", "'\\\\'", "'*'", "'/'", "NEGATIONPRIORITY", "'^'", "CRLF", 
  "COLONCHAR", "IF", "THEN", "ELSE", "ELSEIF", "ENDIF", "SELECT", "CASE", 
  "ENDSELECT", "IS", "WEND", "DO", "LOOP", "UNTIL", "WHILE", "EXITDO", 
  "DOWHILE", "DOUNTIL", "LOOPWHILE", "LOOPUNTIL", "SUB", "ENDSUB", 
  "EXITSUB", "DECLARESUB", "FUNCTION", "ENDFUNCTION", "EXITFUNCTION", 
  "DECLAREFUNCTION", "CALL", "FOR", "TO", "STEP", "NEXT", "EXITFOR", 
  "GOTO", "GOSUB", "RETURN", "END", "LET", "NUMBER", "STRING", 
  "IDENTIFIER", "FUNCTIONNAME", "SUBNAME", "CONSTNAME", "PRINT", "USING", 
  "FILENUM", "LPRINT", "DEFINT", "DEFSNG", "DEFDBL", "DEFSTR", "DEFLNG", 
  "INTEGER", "SINGLE", "DOUBLE", "LONG", "AS", "TYPE", "ENDTYPE", "DIM", 
  "SHARED", "CONST", "'('", "')'", "','", "';'", "$accept", "program", 
  "definitionlist", "definition", "functionparamlistdeclaration", "sub", 
  "function", "declaresub", "declarefunction", "paramlistdeclaration", 
  "paramdeclaration", "typedef", "typeelements", "typeelement", 
  "typeelementdef", "deftypedef", "characterranges", "characterrange", 
  "constdef", "shortstatementonly", "shortstatementsnotempty", 
  "shortstatements", "shortif", "shortifblock", "shortdoloop", 
  "shortwhile", "shortfornext", "shortselect", "shortcaselist", 
  "longstatement", "longstructure", "longif", "longelselist", 
  "longdoloop", "longwhile", "longfornext", "longselect", "longcaselist", 
  "longstatements", "longstatementsnotempty", "forstep", "casevalue", 
  "casevalues", "separatorsnotempty", "separator", "simplestatement", 
  "assignment", "subcall", "subcallparamlist", "subcallparams", "print", 
  "printspec", "printparams", "dim", "dimdefs", "dimdef", "dimindexdefs", 
  "dimindexdef", "numexpr", "boolexpr", "stringexpr", "expr", "onechar", 
  "label", "functioncall", "indexlist", "var", "target", "type", 
  "usertype", "newsubname", "newfunctionname", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const unsigned short yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,    60,
      62,    61,   264,   265,   266,    43,    45,   267,    92,    42,
      47,   268,    94,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   289,   290,   291,   292,   293,   294,   295,
     296,   297,   298,   299,   300,   301,   302,   303,   304,   305,
     306,   307,   308,   309,   310,   311,   312,   313,   314,   315,
     316,   317,   318,   319,   320,   321,   322,   323,   324,   325,
     326,   327,   328,   329,   330,   331,   332,   333,    40,    41,
      44,    59
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const unsigned char yyr1[] =
{
       0,    92,    93,    94,    94,    95,    95,    95,    95,    95,
      95,    95,    95,    95,    96,    96,    96,    97,    98,    99,
     100,   101,   101,   102,   102,   103,   104,   104,   105,   105,
     106,   106,   107,   107,   107,   107,   107,   108,   108,   109,
     109,   110,   111,   111,   111,   111,   111,   111,   112,   112,
     113,   113,   114,   114,   114,   114,   115,   115,   116,   116,
     116,   116,   116,   117,   118,   119,   120,   120,   121,   121,
     121,   122,   122,   122,   122,   122,   123,   124,   124,   124,
     125,   125,   125,   125,   125,   126,   127,   128,   129,   129,
     130,   130,   131,   131,   132,   132,   133,   133,   133,   133,
     133,   133,   133,   133,   133,   134,   134,   135,   135,   136,
     136,   137,   137,   137,   137,   137,   137,   137,   137,   137,
     137,   137,   137,   137,   137,   137,   138,   139,   139,   139,
     140,   140,   141,   141,   142,   142,   142,   143,   143,   144,
     144,   144,   144,   144,   144,   145,   145,   146,   146,   147,
     147,   147,   147,   148,   148,   149,   149,   150,   151,   152,
     153,   153,   153,   153,   153,   153,   153,   153,   153,   153,
     153,   153,   153,   153,   153,   153,   153,   153,   153,   153,
     153,   153,   153,   153,   153,   153,   154,   155,   156,   156,
     157,   157,   158,   158,   159,   160,   160,   160,   160,   160,
     160,   161,   162,   163
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const unsigned char yyr2[] =
{
       0,     2,     1,     2,     0,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     3,     2,     0,     7,     7,     4,
       4,     3,     1,     3,     1,     6,     2,     1,     2,     1,
       5,     3,     3,     3,     3,     3,     3,     3,     1,     3,
       1,     5,     1,     1,     1,     1,     1,     1,     3,     1,
       1,     0,     6,     5,     5,     4,     1,     1,     4,     5,
       5,     5,     5,     5,    10,     6,     5,     0,     2,     2,
       2,     1,     1,     1,     1,     1,     7,     6,     3,     0,
       4,     5,     5,     5,     5,     5,    10,     6,     5,     0,
       1,     0,     2,     1,     2,     0,     1,     3,     3,     3,
       3,     3,     3,     3,     1,     3,     1,     2,     1,     1,
       1,     2,     1,     2,     2,     2,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     2,     5,     2,
       1,     0,     3,     1,     4,     2,     2,     4,     1,     3,
       2,     3,     2,     1,     0,     3,     2,     3,     1,     6,
       4,     3,     1,     3,     1,     3,     1,     1,     1,     1,
       3,     3,     3,     3,     3,     2,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     2,
       3,     1,     1,     1,     1,     1,     1,     1,     4,     1,
       3,     1,     4,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const unsigned char yydefact[] =
{
       4,     0,     2,     1,    13,     0,     0,     0,     0,   118,
       0,     0,     0,   120,     0,     0,   121,     0,     0,     0,
     119,     0,     0,   117,   122,     0,   193,   131,   144,   144,
       0,     0,     0,     0,     0,     0,     0,     0,     3,     5,
       6,     7,     8,     9,    10,    11,     0,    12,     0,    71,
      73,    72,    74,    75,     0,   112,   123,   124,   125,   194,
       0,     0,     0,   183,   184,   189,   185,     0,     0,   158,
     182,   181,     0,   110,   109,    91,   108,     0,     0,     0,
      16,   202,    16,    16,   203,    16,   129,     0,   115,   187,
     113,   116,   114,   111,     0,   127,   130,   133,     0,     0,
     135,   138,   143,   136,   186,     0,    38,    40,     0,     0,
       0,     0,     0,   152,     0,   146,   148,     0,    70,    68,
      69,     0,   165,   179,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    93,     0,    90,   107,
      91,    91,    91,     0,     0,     0,     0,     0,   131,     0,
     191,   157,     0,     0,     0,   159,   144,   142,   140,    32,
       0,     0,    33,    34,    35,    36,     0,     0,     0,   145,
       0,     0,   126,     0,   180,    91,     0,     0,     0,     0,
       0,     0,     0,     0,    56,    49,    57,    43,    55,    45,
      44,    46,    47,    42,   161,   160,   163,   162,   164,   167,
     166,   168,   171,   170,   169,   172,   173,   174,   175,   177,
     176,   178,    89,    80,     0,     0,    92,     0,     0,     0,
      24,    15,     0,    22,    91,    19,    91,    20,     0,     0,
     192,     0,   132,   144,   134,   141,   139,    37,    39,    29,
       0,     0,    27,     0,   198,   201,   195,   196,   197,   199,
     151,   200,     0,   154,   156,   147,     0,   188,    79,     0,
      53,     0,    51,     0,     0,     0,     0,     0,    54,     0,
      83,    84,    85,    81,    82,     0,    14,     0,     0,     0,
     128,     0,   190,   137,     0,     0,    26,    28,     0,   150,
       0,     0,    41,     0,     0,     0,     0,     0,    50,     0,
      51,    51,    51,     0,    48,    52,     0,    87,    23,    21,
       0,     0,    95,    31,    25,     0,     0,   153,   155,    91,
       0,    76,    67,    58,     0,     0,     0,     0,     0,     0,
      96,     0,   106,     0,   104,    17,    18,     0,     0,     0,
     149,    78,     0,     0,    61,    62,    63,    59,    60,     0,
       0,     0,     0,     0,     0,     0,     0,    91,     0,    94,
      91,    30,    91,     0,    65,    95,    98,    97,    99,   102,
     101,   100,   105,    88,   103,     0,    79,     0,     0,    86,
      77,    51,    51,    66,     0,    64
};

/* YYDEFGOTO[NTERM-NUM]. */
static const short yydefgoto[] =
{
      -1,     1,     2,    38,   154,    39,    40,    41,    42,   232,
     233,    43,   251,   252,   253,    44,   105,   106,    45,   195,
     308,   309,    46,   198,   199,   200,   201,   202,   353,   146,
      48,    49,   305,    50,    51,    52,    53,   279,   147,   148,
     348,   342,   343,    75,    76,    54,    55,    56,    95,    96,
      57,   100,   101,    58,   115,   116,   262,   263,   264,    68,
     164,    69,   107,    90,    70,   162,    71,    60,   260,   261,
      82,    85
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -270
static const short yypact[] =
{
    -270,    50,   399,  -270,  -270,   178,    15,     7,   178,  -270,
     178,   178,    -9,  -270,     2,     4,  -270,     9,    19,    16,
    -270,   -18,    88,  -270,  -270,    16,    72,   178,   289,    64,
      26,    26,    26,    26,    26,    66,   -25,   104,  -270,  -270,
    -270,  -270,  -270,  -270,  -270,  -270,     7,  -270,     7,  -270,
    -270,  -270,  -270,  -270,     7,  -270,  -270,  -270,  -270,  -270,
     171,   178,   178,  -270,  -270,    86,  -270,   178,   158,   836,
    -270,  -270,   178,  -270,  -270,   509,  -270,     7,     7,     7,
     102,  -270,   102,   102,  -270,   102,   105,   192,  -270,  -270,
    -270,  -270,  -270,  -270,   178,  -270,   118,   836,   178,   120,
    -270,    87,   836,  -270,  -270,   -11,  -270,   196,    -7,    -5,
       3,    13,   204,    -4,   154,   150,  -270,   236,     7,     7,
       7,   178,   882,   234,   178,   388,   458,   178,   178,   178,
     178,   178,   178,   178,   178,   178,   178,   178,   178,   178,
     178,   178,   178,   178,   178,   767,  -270,    46,   632,  -270,
     509,   509,   509,   -38,   246,   251,   259,   260,   178,   178,
    -270,   836,    99,   178,   172,   836,    64,   178,   178,  -270,
      26,    26,  -270,  -270,  -270,  -270,    12,    92,   178,   150,
     154,   178,   836,   112,  -270,   632,   178,   591,   253,   241,
     178,   178,   178,    16,  -270,  -270,   261,  -270,   262,  -270,
    -270,  -270,  -270,  -270,   854,   854,   868,   868,   882,    37,
      37,    37,    37,    37,    37,   242,   242,   177,   119,   234,
     234,   234,     7,  -270,   178,   178,  -270,   252,   255,   256,
     205,  -270,   147,  -270,   632,  -270,   632,  -270,   199,   245,
    -270,   178,   836,   178,  -270,   836,   836,  -270,  -270,  -270,
     214,   114,  -270,    43,  -270,  -270,  -270,  -270,  -270,  -270,
    -270,  -270,   163,  -270,   247,  -270,   815,  -270,   227,   274,
    -270,   178,   670,   278,   282,   288,   304,   670,   591,   240,
    -270,  -270,  -270,  -270,  -270,    92,  -270,   254,   272,   271,
    -270,   178,  -270,    87,    92,   298,  -270,  -270,   257,   244,
     178,   178,  -270,     7,   178,   294,   550,   793,   261,   125,
     670,   670,   670,   178,  -270,  -270,   348,  -270,  -270,  -270,
     305,   306,   277,  -270,  -270,   264,    92,  -270,  -270,   509,
     307,  -270,  -270,  -270,   178,   178,   300,   299,   308,   293,
    -270,   212,  -270,    -3,   747,  -270,  -270,   178,     7,    92,
    -270,  -270,     7,   249,  -270,  -270,  -270,  -270,  -270,   178,
     178,   178,   178,   178,   178,   178,   348,   509,   178,  -270,
     509,  -270,   509,   348,  -270,   277,   836,   836,   836,   836,
     836,   836,  -270,  -270,   836,   295,   227,    52,   334,  -270,
    -270,   670,   670,  -270,   310,  -270
};

/* YYPGOTO[NTERM-NUM].  */
static const short yypgoto[] =
{
    -270,  -270,  -270,  -270,   146,  -270,  -270,  -270,  -270,  -270,
      74,  -270,  -270,   111,  -270,  -270,   131,   193,  -270,    90,
    -119,  -269,   -97,  -176,  -270,  -270,  -270,  -270,  -270,     6,
    -270,  -270,   -15,  -270,  -270,  -270,  -270,  -270,  -137,  -270,
      -6,     8,    -1,   -45,   -56,   -61,   351,  -270,   215,   258,
    -270,   -19,   135,  -270,   265,   200,  -270,    83,   -34,    14,
    -270,   -23,   213,   363,  -270,  -270,    -2,   -17,  -257,  -270,
    -270,  -270
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, parse error.  */
#define YYTABLE_NINF -1
static const unsigned short yytable[] =
{
      59,   118,    87,   119,    97,   102,   102,   196,    47,   120,
     103,   270,   169,   227,   228,   229,   172,    59,   173,   149,
      73,    74,    77,    59,    78,    79,   174,   230,   318,   197,
      73,    74,   150,   151,   152,   249,   175,   323,   122,   123,
     113,   336,   337,   338,   125,    88,    72,    89,   268,   145,
       3,   231,   138,   139,   140,   141,   142,   143,    80,   144,
     160,   114,   149,   149,   149,   203,   297,    81,   196,   350,
      83,   161,    61,    59,    84,   165,   391,   250,   177,   170,
      62,    26,   223,   170,   178,   170,    86,   366,   224,   225,
     197,   104,   371,   170,   149,   149,   149,   288,   182,   289,
     222,    97,   315,   170,   204,   205,   206,   207,   208,   209,
     210,   211,   212,   213,   214,   215,   216,   217,   218,   219,
     220,   221,   393,   394,    59,   239,   203,    63,    64,    26,
      65,   112,    66,   298,    98,    97,   161,   249,   142,   143,
     242,   144,   366,   102,   245,   246,    59,   244,    59,    59,
      59,    91,    67,    89,   226,   161,   254,   255,   266,   196,
      94,   333,   108,   109,   110,   111,   149,   334,   335,   117,
     256,   257,   258,   259,   124,   197,   276,   167,   168,   250,
     197,   197,   121,    59,   126,    59,    61,   196,   240,   241,
     153,    59,   351,   158,    62,   141,   142,   143,   295,   144,
     269,   267,   163,   159,   273,   274,   275,   292,   163,   197,
     166,   203,   171,   197,   197,   197,   203,   203,   161,   113,
     102,   360,   361,   362,   363,   364,   365,   176,   155,   156,
     383,   157,    59,   385,    59,   386,   286,   287,   280,   281,
     180,    63,    64,    26,    65,   203,    66,   181,   307,   203,
     203,   203,   299,   300,   303,   304,   144,   322,   329,   140,
     141,   142,   143,   243,   144,   272,    67,   328,   161,   234,
      59,   316,   317,   149,   235,    59,    59,   161,   161,   339,
     373,   374,   236,   237,   271,   277,   282,   285,   290,   278,
     161,   283,   284,   344,   197,   197,   294,    61,   367,   291,
     306,   301,   310,   370,    59,    62,   311,   372,    59,    59,
      59,   149,   312,   369,   149,   313,   149,   320,   330,   230,
     321,   324,   325,   331,   161,   375,   326,    59,   345,   346,
     203,   203,   347,   352,   356,   357,   161,   376,   377,   378,
     379,   380,   381,   344,   358,   384,   349,   359,   354,   355,
     344,   389,    63,    64,    26,    65,    61,    66,   392,    98,
      99,   319,   296,   247,    62,    59,   395,   314,    59,   388,
      59,   390,   387,   238,   382,   340,    93,    67,   293,   179,
     265,   341,   183,   327,   248,    92,     0,     0,     0,    59,
      59,   127,   128,   129,   130,   131,     0,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,     0,
     144,    63,    64,    26,    65,     0,    66,     0,     0,     0,
       0,     0,     4,     0,     5,     0,     0,     0,     0,     6,
       0,     0,     0,     0,     7,     0,    67,     8,     9,    10,
      11,     0,     0,    12,     0,    13,    14,    15,     0,    16,
      17,    18,    19,     0,     0,     0,    20,    21,    22,    23,
      24,    25,     0,     0,    26,     0,    27,     0,    28,     0,
       0,    29,    30,    31,    32,    33,    34,   184,     0,     0,
       0,   185,    35,   186,    36,   187,    37,     0,   188,     0,
       0,     0,     0,   189,     0,     0,   190,     9,   191,   192,
       0,     0,     0,     0,    13,     0,     0,     0,    16,     0,
      18,   193,     0,     0,     0,    20,    21,    22,    23,    24,
      25,   194,     0,    26,     0,    27,     0,    28,     0,     0,
      29,     0,    73,    74,     5,     0,     0,     0,     0,     6,
       0,     0,     0,    36,     7,     0,     0,     8,     9,    10,
      11,     0,     0,     0,     0,    13,     0,     0,     0,    16,
       0,    18,    19,     0,     0,     0,    20,    21,    22,    23,
      24,    25,     0,     0,    26,   186,    27,   187,    28,     0,
     188,    29,     0,     0,     0,   189,     0,     0,   190,     9,
     191,   192,     0,     0,    36,     0,    13,     0,     0,     0,
      16,     0,    18,   193,     0,     0,     0,    20,    21,    22,
      23,    24,    25,   194,     0,    26,   186,    27,     0,    28,
       0,   188,    29,     0,     0,     0,   189,     0,     0,   190,
       9,   191,   192,     0,     0,    36,     0,    13,     0,     0,
       0,    16,     0,    18,   193,     0,     0,     0,    20,    21,
      22,    23,    24,    25,   194,     0,    26,     5,    27,     0,
      28,     0,     6,    29,     0,     0,     0,     7,     0,     0,
       8,     9,    10,    11,     0,     0,    36,     0,    13,     0,
       0,     0,    16,     0,    18,    19,     0,     0,     0,    20,
      21,    22,    23,    24,    25,   186,     0,    26,     0,    27,
     188,    28,     0,     0,    29,   189,     0,     0,   190,     9,
     191,   192,     0,     0,     0,     0,    13,    36,     0,     0,
      16,     0,    18,   193,     0,     0,     0,    20,    21,    22,
      23,    24,    25,     0,     0,    26,     0,    27,     0,    28,
       0,     0,    29,     0,     0,     0,     0,     0,     0,     0,
     127,   128,   129,   130,   131,    36,   132,   133,   134,   135,
     136,   137,   138,   139,   140,   141,   142,   143,     0,   144,
     127,   128,   129,   130,   131,     0,   132,   133,   134,   135,
     136,   137,   138,   139,   140,   141,   142,   143,     0,   144,
      73,    74,     0,     0,     0,     0,   127,   128,   129,   130,
     131,   368,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,     0,   144,     0,   332,   127,   128,
     129,   130,   131,     0,   132,   133,   134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,     0,   144,   302,   127,
     128,   129,   130,   131,     0,   132,   133,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,     0,   144,   129,
     130,   131,     0,   132,   133,   134,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   131,   144,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,     0,
     144,   132,   133,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,     0,   144
};

static const short yycheck[] =
{
       2,    46,    19,    48,    27,    28,    29,   126,     2,    54,
      29,   187,    23,   150,   151,   152,    23,    19,    23,    75,
      23,    24,     8,    25,    10,    11,    23,    65,   285,   126,
      23,    24,    77,    78,    79,    23,    23,   294,    61,    62,
      65,   310,   311,   312,    67,    63,    31,    65,   185,    72,
       0,    89,    15,    16,    17,    18,    19,    20,    67,    22,
      94,    86,   118,   119,   120,   126,    23,    65,   187,   326,
      66,    94,     8,    75,    65,    98,    24,    65,    82,    90,
      16,    65,    36,    90,    88,    90,    67,    90,    42,    43,
     187,    65,   349,    90,   150,   151,   152,   234,   121,   236,
     145,   124,   278,    90,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   391,   392,   126,   159,   187,    63,    64,    65,
      66,    65,    68,    90,    70,   158,   159,    23,    19,    20,
     163,    22,    90,   166,   167,   168,   148,   166,   150,   151,
     152,    63,    88,    65,   148,   178,    64,    65,   181,   278,
      88,    36,    31,    32,    33,    34,   222,    42,    43,    65,
      78,    79,    80,    81,    88,   272,   193,    90,    91,    65,
     277,   278,    11,   185,    26,   187,     8,   306,    89,    90,
      88,   193,   329,    88,    16,    18,    19,    20,    84,    22,
     186,    89,    90,    11,   190,   191,   192,   241,    90,   306,
      90,   272,    16,   310,   311,   312,   277,   278,   241,    65,
     243,     9,    10,    11,    12,    13,    14,    23,    82,    83,
     367,    85,   234,   370,   236,   372,    89,    90,   224,   225,
      90,    63,    64,    65,    66,   306,    68,    11,   271,   310,
     311,   312,    89,    90,    27,    28,    22,   291,   303,    17,
      18,    19,    20,    91,    22,    24,    88,   301,   291,    23,
     272,    31,    32,   329,    23,   277,   278,   300,   301,   313,
      31,    32,    23,    23,    31,    24,    34,    82,    89,    27,
     313,    36,    36,   316,   391,   392,    82,     8,   343,    54,
      26,    54,    24,   348,   306,    16,    24,   352,   310,   311,
     312,   367,    24,   347,   370,    11,   372,    45,   304,    65,
      49,    23,    65,    29,   347,   359,    82,   329,    23,    23,
     391,   392,    55,    26,    34,    36,   359,   360,   361,   362,
     363,   364,   365,   366,    36,   368,    82,    54,   334,   335,
     373,    56,    63,    64,    65,    66,     8,    68,    24,    70,
      71,   287,   251,   170,    16,   367,    56,   277,   370,   375,
     372,   386,   373,   158,   366,    27,    25,    88,   243,   114,
     180,    33,   124,   300,   171,    22,    -1,    -1,    -1,   391,
     392,     3,     4,     5,     6,     7,    -1,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,    63,    64,    65,    66,    -1,    68,    -1,    -1,    -1,
      -1,    -1,    23,    -1,    25,    -1,    -1,    -1,    -1,    30,
      -1,    -1,    -1,    -1,    35,    -1,    88,    38,    39,    40,
      41,    -1,    -1,    44,    -1,    46,    47,    48,    -1,    50,
      51,    52,    53,    -1,    -1,    -1,    57,    58,    59,    60,
      61,    62,    -1,    -1,    65,    -1,    67,    -1,    69,    -1,
      -1,    72,    73,    74,    75,    76,    77,    89,    -1,    -1,
      -1,    23,    83,    25,    85,    27,    87,    -1,    30,    -1,
      -1,    -1,    -1,    35,    -1,    -1,    38,    39,    40,    41,
      -1,    -1,    -1,    -1,    46,    -1,    -1,    -1,    50,    -1,
      52,    53,    -1,    -1,    -1,    57,    58,    59,    60,    61,
      62,    63,    -1,    65,    -1,    67,    -1,    69,    -1,    -1,
      72,    -1,    23,    24,    25,    -1,    -1,    -1,    -1,    30,
      -1,    -1,    -1,    85,    35,    -1,    -1,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    46,    -1,    -1,    -1,    50,
      -1,    52,    53,    -1,    -1,    -1,    57,    58,    59,    60,
      61,    62,    -1,    -1,    65,    25,    67,    27,    69,    -1,
      30,    72,    -1,    -1,    -1,    35,    -1,    -1,    38,    39,
      40,    41,    -1,    -1,    85,    -1,    46,    -1,    -1,    -1,
      50,    -1,    52,    53,    -1,    -1,    -1,    57,    58,    59,
      60,    61,    62,    63,    -1,    65,    25,    67,    -1,    69,
      -1,    30,    72,    -1,    -1,    -1,    35,    -1,    -1,    38,
      39,    40,    41,    -1,    -1,    85,    -1,    46,    -1,    -1,
      -1,    50,    -1,    52,    53,    -1,    -1,    -1,    57,    58,
      59,    60,    61,    62,    63,    -1,    65,    25,    67,    -1,
      69,    -1,    30,    72,    -1,    -1,    -1,    35,    -1,    -1,
      38,    39,    40,    41,    -1,    -1,    85,    -1,    46,    -1,
      -1,    -1,    50,    -1,    52,    53,    -1,    -1,    -1,    57,
      58,    59,    60,    61,    62,    25,    -1,    65,    -1,    67,
      30,    69,    -1,    -1,    72,    35,    -1,    -1,    38,    39,
      40,    41,    -1,    -1,    -1,    -1,    46,    85,    -1,    -1,
      50,    -1,    52,    53,    -1,    -1,    -1,    57,    58,    59,
      60,    61,    62,    -1,    -1,    65,    -1,    67,    -1,    69,
      -1,    -1,    72,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,     4,     5,     6,     7,    85,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
       3,     4,     5,     6,     7,    -1,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    -1,    22,
      23,    24,    -1,    -1,    -1,    -1,     3,     4,     5,     6,
       7,    54,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    -1,    22,    -1,    24,     3,     4,
       5,     6,     7,    -1,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    -1,    22,    23,     3,
       4,     5,     6,     7,    -1,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    -1,    22,     5,
       6,     7,    -1,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,     7,    22,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    -1,
      22,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    -1,    22
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const unsigned char yystos[] =
{
       0,    93,    94,     0,    23,    25,    30,    35,    38,    39,
      40,    41,    44,    46,    47,    48,    50,    51,    52,    53,
      57,    58,    59,    60,    61,    62,    65,    67,    69,    72,
      73,    74,    75,    76,    77,    83,    85,    87,    95,    97,
      98,    99,   100,   103,   107,   110,   114,   121,   122,   123,
     125,   126,   127,   128,   137,   138,   139,   142,   145,   158,
     159,     8,    16,    63,    64,    66,    68,    88,   151,   153,
     156,   158,    31,    23,    24,   135,   136,   151,   151,   151,
      67,    65,   162,    66,    65,   163,    67,   159,    63,    65,
     155,    63,   155,   138,    88,   140,   141,   153,    70,    71,
     143,   144,   153,   143,    65,   108,   109,   154,   108,   108,
     108,   108,    65,    65,    86,   146,   147,    65,   135,   135,
     135,    11,   153,   153,    88,   153,    26,     3,     4,     5,
       6,     7,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    22,   153,   121,   130,   131,   136,
     135,   135,   135,    88,    96,    96,    96,    96,    88,    11,
     150,   153,   157,    90,   152,   153,    90,    90,    91,    23,
      90,    16,    23,    23,    23,    23,    23,    82,    88,   146,
      90,    11,   153,   141,    89,    23,    25,    27,    30,    35,
      38,    40,    41,    53,    63,   111,   112,   114,   115,   116,
     117,   118,   119,   137,   153,   153,   153,   153,   153,   153,
     153,   153,   153,   153,   153,   153,   153,   153,   153,   153,
     153,   153,   135,    36,    42,    43,   121,   130,   130,   130,
      65,    89,   101,   102,    23,    23,    23,    23,   140,   150,
      89,    90,   153,    91,   143,   153,   153,   109,   154,    23,
      65,   104,   105,   106,    64,    65,    78,    79,    80,    81,
     160,   161,   148,   149,   150,   147,   153,    89,   130,   151,
     115,    31,    24,   151,   151,   151,   159,    24,    27,   129,
     151,   151,    34,    36,    36,    82,    89,    90,   130,   130,
      89,    54,   150,   144,    82,    84,   105,    23,    90,    89,
      90,    54,    23,    27,    28,   124,    26,   153,   112,   113,
      24,    24,    24,    11,   111,   115,    31,    32,   160,   102,
      45,    49,   150,   160,    23,    65,    82,   149,   150,   135,
     151,    29,    24,    36,    42,    43,   113,   113,   113,   150,
      27,    33,   133,   134,   153,    23,    23,    55,   132,    82,
     160,   130,    26,   120,   151,   151,    34,    36,    36,    54,
       9,    10,    11,    12,    13,    14,    90,   135,    54,   150,
     135,   160,   135,    31,    32,   150,   153,   153,   153,   153,
     153,   153,   133,   130,   153,   130,   130,   134,   132,    56,
     124,    24,    24,   113,   113,    56
};

#if ! defined (YYSIZE_T) && defined (__SIZE_TYPE__)
# define YYSIZE_T __SIZE_TYPE__
#endif
#if ! defined (YYSIZE_T) && defined (size_t)
# define YYSIZE_T size_t
#endif
#if ! defined (YYSIZE_T)
# if defined (__STDC__) || defined (__cplusplus)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# endif
#endif
#if ! defined (YYSIZE_T)
# define YYSIZE_T unsigned int
#endif

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		-2
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrlab1

/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yychar1 = YYTRANSLATE (yychar);				\
      YYPOPSTACK;						\
      goto yybackup;						\
    }								\
  else								\
    { 								\
      yyerror ("syntax error: cannot back up");			\
      YYERROR;							\
    }								\
while (0)

#define YYTERROR	1
#define YYERRCODE	256

/* YYLLOC_DEFAULT -- Compute the default location (before the actions
   are run).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)           \
  Current.first_line   = Rhs[1].first_line;      \
  Current.first_column = Rhs[1].first_column;    \
  Current.last_line    = Rhs[N].last_line;       \
  Current.last_column  = Rhs[N].last_column;
#endif

/* YYLEX -- calling `yylex' with the right arguments.  */

#define YYLEX	yylex ()

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (0)
# define YYDSYMPRINT(Args)			\
do {						\
  if (yydebug)					\
    yysymprint Args;				\
} while (0)
/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YYDSYMPRINT(Args)
#endif /* !YYDEBUG */

/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   SIZE_MAX < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#if YYMAXDEPTH == 0
# undef YYMAXDEPTH
#endif

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined (__GLIBC__) && defined (_STRING_H)
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
static YYSIZE_T
#   if defined (__STDC__) || defined (__cplusplus)
yystrlen (const char *yystr)
#   else
yystrlen (yystr)
     const char *yystr;
#   endif
{
  register const char *yys = yystr;

  while (*yys++ != '\0')
    continue;

  return yys - yystr - 1;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined (__GLIBC__) && defined (_STRING_H) && defined (_GNU_SOURCE)
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
#   if defined (__STDC__) || defined (__cplusplus)
yystpcpy (char *yydest, const char *yysrc)
#   else
yystpcpy (yydest, yysrc)
     char *yydest;
     const char *yysrc;
#   endif
{
  register char *yyd = yydest;
  register const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

#endif /* !YYERROR_VERBOSE */



#if YYDEBUG
/*-----------------------------.
| Print this symbol on YYOUT.  |
`-----------------------------*/

static void
#if defined (__STDC__) || defined (__cplusplus)
yysymprint (FILE* yyout, int yytype, YYSTYPE yyvalue)
#else
yysymprint (yyout, yytype, yyvalue)
    FILE* yyout;
    int yytype;
    YYSTYPE yyvalue;
#endif
{
  /* Pacify ``unused variable'' warnings.  */
  (void) yyvalue;

  if (yytype < YYNTOKENS)
    {
      YYFPRINTF (yyout, "token %s (", yytname[yytype]);
# ifdef YYPRINT
      YYPRINT (yyout, yytoknum[yytype], yyvalue);
# endif
    }
  else
    YYFPRINTF (yyout, "nterm %s (", yytname[yytype]);

  switch (yytype)
    {
      default:
        break;
    }
  YYFPRINTF (yyout, ")");
}
#endif /* YYDEBUG. */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
#if defined (__STDC__) || defined (__cplusplus)
yydestruct (int yytype, YYSTYPE yyvalue)
#else
yydestruct (yytype, yyvalue)
    int yytype;
    YYSTYPE yyvalue;
#endif
{
  /* Pacify ``unused variable'' warnings.  */
  (void) yyvalue;

  switch (yytype)
    {
      default:
        break;
    }
}



/* The user can define YYPARSE_PARAM as the name of an argument to be passed
   into yyparse.  The argument should have type void *.
   It should actually point to an object.
   Grammar actions can access the variable by casting it
   to the proper pointer type.  */

#ifdef YYPARSE_PARAM
# if defined (__STDC__) || defined (__cplusplus)
#  define YYPARSE_PARAM_ARG void *YYPARSE_PARAM
#  define YYPARSE_PARAM_DECL
# else
#  define YYPARSE_PARAM_ARG YYPARSE_PARAM
#  define YYPARSE_PARAM_DECL void *YYPARSE_PARAM;
# endif
#else /* !YYPARSE_PARAM */
# define YYPARSE_PARAM_ARG
# define YYPARSE_PARAM_DECL
#endif /* !YYPARSE_PARAM */

/* Prevent warning if -Wstrict-prototypes.  */
#ifdef __GNUC__
# ifdef YYPARSE_PARAM
int yyparse (void *);
# else
int yyparse (void);
# endif
#endif


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of parse errors so far.  */
int yynerrs;


int
yyparse (YYPARSE_PARAM_ARG)
     YYPARSE_PARAM_DECL
{
  
  register int yystate;
  register int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Lookahead token as an internal (translated) token number.  */
  int yychar1 = 0;

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  short	yyssa[YYINITDEPTH];
  short *yyss = yyssa;
  register short *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  register YYSTYPE *yyvsp;



#define YYPOPSTACK   (yyvsp--, yyssp--)

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* When reducing, the number of symbols on the RHS of the reduced
     rule.  */
  int yylen;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed. so pushing a state here evens the stacks.
     */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyssp >= yyss + yystacksize - 1)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack. Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	short *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow ("parser stack overflow",
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyoverflowlab;
# else
      /* Extend the stack our own way.  */
      if (yystacksize >= YYMAXDEPTH)
	goto yyoverflowlab;
      yystacksize *= 2;
      if (yystacksize > YYMAXDEPTH)
	yystacksize = YYMAXDEPTH;

      {
	short *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyoverflowlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyssp >= yyss + yystacksize - 1)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

/* Do appropriate processing given the current state.  */
/* Read a lookahead token if we need one and don't already have one.  */
/* yyresume: */

  /* First try to decide what to do without reference to lookahead token.  */

  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* yychar is either YYEMPTY or YYEOF
     or a valid token in external form.  */

  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  /* Convert token to internal form (in yychar1) for indexing tables with.  */

  if (yychar <= 0)		/* This means end of input.  */
    {
      yychar1 = 0;
      yychar = YYEOF;		/* Don't call YYLEX any more.  */

      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yychar1 = YYTRANSLATE (yychar);

      /* We have to keep this `#if YYDEBUG', since we use variables
	 which are defined only if `YYDEBUG' is set.  */
      YYDPRINTF ((stderr, "Next token is "));
      YYDSYMPRINT ((stderr, yychar1, yylval));
      YYDPRINTF ((stderr, "\n"));
    }

  /* If the proper action on seeing token YYCHAR1 is to reduce or to
     detect an error, take that action.  */
  yyn += yychar1;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yychar1)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Shift the lookahead token.  */
  YYDPRINTF ((stderr, "Shifting token %d (%s), ",
	      yychar, yytname[yychar1]));

  /* Discard the token being shifted unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  *++yyvsp = yylval;


  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  yystate = yyn;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];



#if YYDEBUG
  /* We have to keep this `#if YYDEBUG', since we use variables which
     are defined only if `YYDEBUG' is set.  */
  if (yydebug)
    {
      int yyi;

      YYFPRINTF (stderr, "Reducing via rule %d (line %d), ",
		 yyn - 1, yyrline[yyn]);

      /* Print the symbols being reduced, and their result.  */
      for (yyi = yyprhs[yyn]; yyrhs[yyi] >= 0; yyi++)
	YYFPRINTF (stderr, "%s ", yytname[yyrhs[yyi]]);
      YYFPRINTF (stderr, " -> %s\n", yytname[yyr1[yyn]]);
    }
#endif
  switch (yyn)
    {
        case 17:
#line 88 "qb.y"
    {3}
    break;

  case 202:
#line 439 "qb.y"
    {/* fprintf(stderr, "Got new sub name: '%s'\n", yytext); */}
    break;


    }

/* Line 1016 of /usr/share/bison/yacc.c.  */
#line 1570 "qb.tab.c"

  yyvsp -= yylen;
  yyssp -= yylen;


#if YYDEBUG
  if (yydebug)
    {
      short *yyssp1 = yyss - 1;
      YYFPRINTF (stderr, "state stack now");
      while (yyssp1 != yyssp)
	YYFPRINTF (stderr, " %d", *++yyssp1);
      YYFPRINTF (stderr, "\n");
    }
#endif

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if YYERROR_VERBOSE
      yyn = yypact[yystate];

      if (YYPACT_NINF < yyn && yyn < YYLAST)
	{
	  YYSIZE_T yysize = 0;
	  int yytype = YYTRANSLATE (yychar);
	  char *yymsg;
	  int yyx, yycount;

	  yycount = 0;
	  /* Start YYX at -YYN if negative to avoid negative indexes in
	     YYCHECK.  */
	  for (yyx = yyn < 0 ? -yyn : 0;
	       yyx < (int) (sizeof (yytname) / sizeof (char *)); yyx++)
	    if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	      yysize += yystrlen (yytname[yyx]) + 15, yycount++;
	  yysize += yystrlen ("parse error, unexpected ") + 1;
	  yysize += yystrlen (yytname[yytype]);
	  yymsg = (char *) YYSTACK_ALLOC (yysize);
	  if (yymsg != 0)
	    {
	      char *yyp = yystpcpy (yymsg, "parse error, unexpected ");
	      yyp = yystpcpy (yyp, yytname[yytype]);

	      if (yycount < 5)
		{
		  yycount = 0;
		  for (yyx = yyn < 0 ? -yyn : 0;
		       yyx < (int) (sizeof (yytname) / sizeof (char *));
		       yyx++)
		    if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
		      {
			const char *yyq = ! yycount ? ", expecting " : " or ";
			yyp = yystpcpy (yyp, yyq);
			yyp = yystpcpy (yyp, yytname[yyx]);
			yycount++;
		      }
		}
	      yyerror (yymsg);
	      YYSTACK_FREE (yymsg);
	    }
	  else
	    yyerror ("parse error; also virtual memory exhausted");
	}
      else
#endif /* YYERROR_VERBOSE */
	yyerror ("parse error");
    }
  goto yyerrlab1;


/*----------------------------------------------------.
| yyerrlab1 -- error raised explicitly by an action.  |
`----------------------------------------------------*/
yyerrlab1:
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
	 error, discard it.  */

      /* Return failure if at end of input.  */
      if (yychar == YYEOF)
        {
	  /* Pop the error token.  */
          YYPOPSTACK;
	  /* Pop the rest of the stack.  */
	  while (yyssp > yyss)
	    {
	      YYDPRINTF ((stderr, "Error: popping "));
	      YYDSYMPRINT ((stderr,
			    yystos[*yyssp],
			    *yyvsp));
	      YYDPRINTF ((stderr, "\n"));
	      yydestruct (yystos[*yyssp], *yyvsp);
	      YYPOPSTACK;
	    }
	  YYABORT;
        }

      YYDPRINTF ((stderr, "Discarding token %d (%s).\n",
		  yychar, yytname[yychar1]));
      yydestruct (yychar1, yylval);
      yychar = YYEMPTY;
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */

  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;

      YYDPRINTF ((stderr, "Error: popping "));
      YYDSYMPRINT ((stderr,
		    yystos[*yyssp], *yyvsp));
      YYDPRINTF ((stderr, "\n"));

      yydestruct (yystos[yystate], *yyvsp);
      yyvsp--;
      yystate = *--yyssp;


#if YYDEBUG
      if (yydebug)
	{
	  short *yyssp1 = yyss - 1;
	  YYFPRINTF (stderr, "Error: state stack now");
	  while (yyssp1 != yyssp)
	    YYFPRINTF (stderr, " %d", *++yyssp1);
	  YYFPRINTF (stderr, "\n");
	}
#endif
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  YYDPRINTF ((stderr, "Shifting error token, "));

  *++yyvsp = yylval;


  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*----------------------------------------------.
| yyoverflowlab -- parser overflow comes here.  |
`----------------------------------------------*/
yyoverflowlab:
  yyerror ("parser stack overflow");
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  return yyresult;
}


#line 447 "qb.y"

/* Additional C code */


int main(void)
{
    yydebug=1;
    yyparse();
    return 0;
}

