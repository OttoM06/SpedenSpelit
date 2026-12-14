#ifndef DISPLAY_H
#define DISPLAY_H
#include <arduino.h>

#include "utils.h"

/*
  initializeDisplay subroutine initializes 5 pins needed for controlling 7-segment
  displays in a cascade as follows:
  Arduino pin 12 = serial to parallel component reset
  Arduino pin 11 = serial to parallel component shiftClock
  Arduino pin 10 = serial to parallel component latchClock
  Arduino pin 9  = serial to parallel component outEnable
  Arduino pin 8  = serial to parallel component serialInput
*/
void initializeDisplay(void);


/*
  WriteByte subroutine writes number 0,1,...,9 to
  7-segment display. If there are many 7-segment
  displays cascaded, last parameter can be used to
  control when number is actually shown at the outputs of
  display element.
  
  Parameters:
  uint8_t number: accepts values 0,1,..,9
  
  bool last: either true or false. True = number is displayed
  at the output, false is used if this function is called
  multiple times to write all cascaded numbers to 7-segment
  displays.
*/
void writeByte(uint8_t number, bool last);


/*
  writeHighAndLowNumber subroutine writes a number 0,1,..,99
  to 2 cascaded 7-segment displays. This subroutine uses
  WriteByte subroutine to write 2 numbers to the display.
  
  Parameters:
  
  uint8_t tens: number 0,1,..,9
  uint8_t ones: number 0,1,..,9
  
*/
void writeHighAndLowNumber(uint8_t thousands, uint8_t hundreds, uint8_t tens, uint8_t ones);

/*
  WriteCharByte subroutine writes a character to the 7-segment display.
*/
static void writeCharByte(byte pattern, bool last);

/*
  prints a character to the 7-segment display.
  This function uses writeCharByte to write a character
  to the display. If there are many 7-segment displays cascaded,
  last parameter can be used similarly to the writeByte subroutine.
  
  Parameters:
    char character: character to be printed. Accepts characters
                    a,b,c,d,e,f,g,h and space.
    
    bool last: either true or false. True = number is displayed
              at the output, false is used if this function is called
              multiple times to write all cascaded numbers to 7-segment
              displays.
*/
bool printChar(char character, bool last);

/*
  Prints a string to the 7-segment display using printChar.
*/
void printString(const char* str);

/*
  showResuts(unsigned int result) This function separates thousands, hundreds,
  tens and ones from a result number and calls writeHighAndLowNumber subroutine
  to actually write the number to 7-segment display.
  
  Parameters:
  unsigned int result: A number between 0,1,..,999. This function
*/
void showResult(unsigned int result);

#endif
