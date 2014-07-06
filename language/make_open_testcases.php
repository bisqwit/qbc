<?php

print "REM Valid OPEN statements:\n";

foreach(Array('RANDOM','BINARY','INPUT','OUTPUT','APPEND') as $formode)
foreach(Array('ACCESS READ WRITE','ACCESS READ','ACCESS WRITE','') as $access)
foreach(Array('LOCK READ WRITE','LOCK WRITE','LOCK READ','SHARED','') as $lock)
{
  print("OPEN \"test.txt\" FOR $formode $access $lock AS #57 \n");
  print("OPEN \"test.txt\" FOR $formode $access $lock AS #57 LEN=4\n");
  print("OPEN \"test.txt\" FOR $formode $access $lock AS  57 \n");
  print("OPEN \"test.txt\" FOR $formode $access $lock AS  57 LEN=4\n");
}

foreach(Array('"O"','"i"','"r"','"B"','"A"','"K"','s$') as $mode)
{
  print "OPEN $mode,57,\"test.txt\"\n";
  print "OPEN $mode,57,\"test.txt\",4\n";
}

print "REM INVALID OPEN statements:\n";
?>
'OPEN "test.txt" FOR  4   AS #57
'OPEN "test.txt" FOR PSET AS #57 LEN=4
'OPEN "test.txt"          AS #57
'OPEN "r"        FOR INPUT AS #57
OPEN "test.txt" FOR BINARY AS AS 57
