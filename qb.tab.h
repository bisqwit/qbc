/* A Bison parser, made by GNU Bison 1.875a.  */

/* Skeleton parser for Yacc-like parsing with Bison,
   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003 Free Software Foundation, Inc.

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
     WHILE = 283,
     EXITDO = 284,
     DOWHILE = 285,
     DOUNTIL = 286,
     LOOPWHILE = 287,
     LOOPUNTIL = 288,
     SUB = 289,
     ENDSUB = 290,
     EXITSUB = 291,
     DECLARESUB = 292,
     FUNCTION = 293,
     ENDFUNCTION = 294,
     EXITFUNCTION = 295,
     DECLAREFUNCTION = 296,
     CALL = 297,
     FOR = 298,
     TO = 299,
     STEP = 300,
     NEXT = 301,
     EXITFOR = 302,
     GOTO = 303,
     GOSUB = 304,
     RETURN = 305,
     RESTORE = 306,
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
     OPEN = 319,
     OUTPUT = 320,
     INPUT = 321,
     APPEND = 322,
     RANDOM = 323,
     BINARY = 324,
     WRITE = 325,
     ACCESS = 326,
     LOCK = 327,
     CLOSE = 328,
     ON = 329,
     PLAY = 330,
     STOP = 331,
     OFF = 332,
     POKE = 333,
     SYSTEM = 334,
     LOCATE = 335,
     ERROR = 336,
     RESUME = 337,
     INKEY_S = 338,
     CSRLIN = 339,
     SPACE_S = 340,
     POS = 341,
     LEN = 342,
     FREEFILE = 343,
     DEFINT = 344,
     DEFSNG = 345,
     DEFDBL = 346,
     DEFSTR = 347,
     DEFLNG = 348,
     ONECHAR = 349,
     DATA = 350,
     READ = 351,
     INTEGER = 352,
     SINGLE = 353,
     DOUBLE = 354,
     LONG = 355,
     AS = 356,
     TYPE = 357,
     ENDTYPE = 358,
     DIM = 359,
     REDIM = 360,
     SHARED = 361,
     CONST = 362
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
#define WHILE 283
#define EXITDO 284
#define DOWHILE 285
#define DOUNTIL 286
#define LOOPWHILE 287
#define LOOPUNTIL 288
#define SUB 289
#define ENDSUB 290
#define EXITSUB 291
#define DECLARESUB 292
#define FUNCTION 293
#define ENDFUNCTION 294
#define EXITFUNCTION 295
#define DECLAREFUNCTION 296
#define CALL 297
#define FOR 298
#define TO 299
#define STEP 300
#define NEXT 301
#define EXITFOR 302
#define GOTO 303
#define GOSUB 304
#define RETURN 305
#define RESTORE 306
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
#define OPEN 319
#define OUTPUT 320
#define INPUT 321
#define APPEND 322
#define RANDOM 323
#define BINARY 324
#define WRITE 325
#define ACCESS 326
#define LOCK 327
#define CLOSE 328
#define ON 329
#define PLAY 330
#define STOP 331
#define OFF 332
#define POKE 333
#define SYSTEM 334
#define LOCATE 335
#define ERROR 336
#define RESUME 337
#define INKEY_S 338
#define CSRLIN 339
#define SPACE_S 340
#define POS 341
#define LEN 342
#define FREEFILE 343
#define DEFINT 344
#define DEFSNG 345
#define DEFDBL 346
#define DEFSTR 347
#define DEFLNG 348
#define ONECHAR 349
#define DATA 350
#define READ 351
#define INTEGER 352
#define SINGLE 353
#define DOUBLE 354
#define LONG 355
#define AS 356
#define TYPE 357
#define ENDTYPE 358
#define DIM 359
#define REDIM 360
#define SHARED 361
#define CONST 362




#if ! defined (YYSTYPE) && ! defined (YYSTYPE_IS_DECLARED)
typedef int YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;



