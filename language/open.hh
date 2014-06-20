// OPEN
//
// Syntax 1:
//
//    S
// (  <FOR> <RANDOM>
//  | <FOR> <BINARY>
//  | <FOR> <INPUT>
//  | <FOR> <OUTPUT>
//  | <FOR> <APPEND>
//  |
// )
// (  <ACCESS> <READ>
//  | <ACCESS> <READ> <WRITE>
//  | <ACCESS> <WRITE>
//  |
// )
// (  <LOCK> <READ>
//  | <LOCK> <READ> <WRITE>
//  | <LOCK> <WRITE>
//  | <SHARED>
//  |
// )
//    <AS> F
//  ? <LEN> = N
//
//   Number of possible combinations: 6 * 4 * 5 = 120
//   This is why it is parsed with parser.cc instead.


// Syntax 2:
//
//    S,F,S?,N
