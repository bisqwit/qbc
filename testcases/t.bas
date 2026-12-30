defint a-z

DECLARE FUNCTION FreQ (octave, note, nota$)
DECLARE SUB PlaySound (frq!)    ' plays sine wave fading in and out

DIM SHARED rate&
rate& = _SNDRATE
DO
  PRINT "Enter the octave 1 to 8 (0 quits!):";
  oct% = VAL(INPUT$(1)): PRINT oct%
  IF oct% = 0 THEN EXIT DO
  octave = oct% - 4 '440 is in the 4th octave, 9th note
  COLOR oct% + 1
  PRINT USING "Octave: ##"; oct%
  FOR Note = 0 TO 11  'notes C to B
    fq = FreQ(octave, Note, nota$)
    PRINT USING "#####.## \\"; fq, nota$
    PlaySound (fq)
    IF INKEY$ > "" THEN EXIT DO
  NEXT
LOOP
END

FUNCTION FreQ(octave, note, nota$)
  FreQ = 440 * 2 ^ (octave + (note + 3) / 12 - 1) '* 12 note octave starts at C (3 notes up)
  nota$ = MID$("C C#D D#E F F#G G#A A#B ", note * 2 + 1, 2)
END FUNCTION

SUB PlaySound (frq!)    ' plays sine wave fading in and out
  SndLoop! = 0
  DO WHILE SndLoop! < rate&
    _SNDRAW SIN((2 * 4 * ATN(1) * SndLoop! / rate&) * frq!) * EXP(-(SndLoop! / rate&) * 3)
    SndLoop! = SndLoop! + 1
  LOOP
  DO: LOOP WHILE _SNDRAWLEN   'flush the sound playing buffer
END SUB


