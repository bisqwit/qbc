#ifndef BISON_QB_TAB_H
# define BISON_QB_TAB_H

# ifndef YYSTYPE
#  define YYSTYPE int
#  define YYSTYPE_IS_TRIVIAL 1
# endif
# define	IMP	257
# define	EQV	258
# define	XOR	259
# define	OR	260
# define	AND	261
# define	NOT	262
# define	LESSOREQUAL	263
# define	GREATEROREQUAL	264
# define	NOTEQUAL	265
# define	MOD	266
# define	NEGATIONPRIORITY	267
# define	CRLF	268
# define	COLONCHAR	269
# define	IF	270
# define	THEN	271
# define	ELSE	272
# define	ELSEIF	273
# define	ENDIF	274
# define	SELECT	275
# define	CASE	276
# define	ENDSELECT	277
# define	IS	278
# define	WEND	279
# define	DO	280
# define	LOOP	281
# define	UNTIL	282
# define	WHILE	283
# define	EXITDO	284
# define	DOWHILE	285
# define	DOUNTIL	286
# define	LOOPWHILE	287
# define	LOOPUNTIL	288
# define	SUB	289
# define	ENDSUB	290
# define	EXITSUB	291
# define	DECLARESUB	292
# define	FUNCTION	293
# define	ENDFUNCTION	294
# define	EXITFUNCTION	295
# define	DECLAREFUNCTION	296
# define	CALL	297
# define	FOR	298
# define	TO	299
# define	STEP	300
# define	NEXT	301
# define	EXITFOR	302
# define	GOTO	303
# define	GOSUB	304
# define	RETURN	305
# define	END	306
# define	LET	307
# define	NUMBER	308
# define	STRING	309
# define	IDENTIFIER	310
# define	FUNCTIONNAME	311
# define	SUBNAME	312
# define	CONSTNAME	313
# define	PRINT	314
# define	USING	315
# define	FILENUM	316
# define	LPRINT	317
# define	DEFINT	318
# define	DEFSNG	319
# define	DEFDBL	320
# define	DEFSTR	321
# define	DEFLNG	322
# define	INTEGER	323
# define	SINGLE	324
# define	DOUBLE	325
# define	LONG	326
# define	AS	327
# define	TYPE	328
# define	ENDTYPE	329
# define	DIM	330
# define	SHARED	331
# define	CONST	332


extern YYSTYPE yylval;

#endif /* not BISON_QB_TAB_H */
