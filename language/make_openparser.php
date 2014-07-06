// OPEN
//
// Syntax 1:
//
//    S
// (  <FOR> <INPUT>
//  | <FOR> <OUTPUT>
//  | <FOR> <RANDOM>
//  | <FOR> <APPEND>
//  | <FOR> <BINARY>
//  |
// )
// (  <ACCESS> <READ> <WRITE>
//  | <ACCESS> <READ>
//  | <ACCESS> <WRITE>
//  |
// )
// (  <LOCK> <READ> <WRITE>
//  | <LOCK> <READ>
//  | <LOCK> <WRITE>
//  | <SHARED>
//  |
// )
//    <AS> F
//  ? <LEN> = N
//
//   Number of possible combinations: 6 * 4 * 5 = 120
//   This is why it might be wise to parse with parser.cc instead.


// Syntax 2:
//
//    S,F,S?,N

// B_OPEN(filename,filenumber, mode)
// B_OPEN(filename,filenumber, mode,     reclen)
// B_OPEN(filename,filenumber, mode_str)
// B_OPEN(filename,filenumber, mode_str, reclen)

// reclen is a runtime parsed integer expression
// mode_str is a runtime parsed string variable, expect "I","O","R","A","B"
// mode has bits:  mmmmllaa
//  &0x70 (mmmm):
//    0x00 for INPUT  (default access mode: 0x01)
//    0x10 for OUTPUT (default access mode: 0x12)
//    0x20 for RANDOM (default access mode: 0x23)
//    0x30 for APPEND (default access mode: 0x32)
//    0x50 for BINARY (default access mode: 0x53)
//  &0x0C (ll):
//    0x00 for SHARED
//    0x04 for LOCK READ
//    0x08 for LOCK WRITE
//    0x0C for LOCK READ WRITE
//  &0x03 (aa):
//    0x00 is invalid
//    0x01 for ACCESS READ  (default for INPUT)               - 0x01,0x21,0x51
//    0x02 for ACCESS WRITE (default for OUTPUT and APPEND)   - 0x12,0x22,0x32,0x52
//    0x03 for ACCESS READ WRITE (default for BINARY RANDOM)  - 0x01,0x11,0x21,0x31,0x51

//$TOKEN      OPEN
//$STATEMENT  "I" +0x01,F,S?,N
//$NAME       B_OPEN($3,$2,$*)
#include "macro/open.hh"

//$TOKEN      OPEN
//$STATEMENT  "O" +0x12,F,S?,N
//$NAME       B_OPEN($3,$2,$*)
#include "macro/open.hh"

//$TOKEN      OPEN
//$STATEMENT  "R" +0x23,F,S?,N
//$NAME       B_OPEN($3,$2,$*)
#include "macro/open.hh"

//$TOKEN      OPEN
//$STATEMENT  "A" +0x32,F,S?,N
//$NAME       B_OPEN($3,$2,$*)
#include "macro/open.hh"

//$TOKEN      OPEN
//$STATEMENT  "B" +0x53,F,S?,N
//$NAME       B_OPEN($3,$2,$*)
#include "macro/open.hh"

//$TOKEN      OPEN
//$STATEMENT  S,F,S?,N
//$NAME       B_OPEN($3,$2,$*)
#include "macro/open_old.hh"

<?php

foreach(Array('<INPUT>' =>Array(0,1),
              '<OUTPUT>'=>Array(1,2),
              '<RANDOM>'=>Array(2,3),
              '<APPEND>'=>Array(3,2),
              '<BINARY>'=>Array(5,3)
              ) as $for=>$formode)
foreach(Array('<ACCESS> <READ> <WRITE>'=>3, '<ACCESS> <READ>'=>1, '<ACCESS> <WRITE>'=>2, ''=>3) as $access=>$accessmode)
foreach(Array('<LOCK> <READ> <WRITE>'=>3, '<LOCK> <READ>'=>1, '<LOCK> <WRITE>'=>2, '<SHARED>'=>0, ''=>0) as $lock=>$lockmode)
{
  if(($formode[1] & $accessmode) == 0) continue;
  // INPUT ACCESS WRITE is invalid
  // OUTPUT ACCESS READ is invalid
  // APPEND ACCESS READ is invalid

  print "//\$TOKEN      OPEN\n";
  print "//\$STATEMENT  S ";
  printf("<FOR> %-8s +0x%X %-23s %-21s <AS> +0x%X", $for, $formode[0]*16, $access, $lock, $accessmode + 4 * $lockmode);
  print " F ? <LEN> = N\n";
  print "//\$NAME B_OPEN($1, $4, $2 | $3,$*)\n";

  // Formula: formode0 * 16 + 4 * lockmode + accessmod

  print "#include \"macro/open.hh\"\n";
  print "\n";
}
?>
