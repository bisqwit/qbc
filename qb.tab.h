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

#ifndef BISON_QB_TAB_H
# define BISON_QB_TAB_H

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




#ifndef YYSTYPE
typedef int yystype;
# define YYSTYPE yystype
#endif

extern YYSTYPE yylval;


#endif /* not BISON_QB_TAB_H */

