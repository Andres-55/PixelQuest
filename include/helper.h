#include <avr/io.h>
#include <avr/interrupt.h>
//#include <avr/signal.h>
#include <util/delay.h>

#ifndef HELPER_H
#define HELPER_H

//Functionality - finds the greatest common divisor of two values
//Parameter: Two long int's to find their GCD
//Returns: GCD else 0
unsigned long int findGCD(unsigned long int a, unsigned long int b)
{
	unsigned long int c;
	while(1){
		c = a % b;
		if( c == 0 ) { return b; }
		a = b;
		b = c;
	}
	return 0;
}

unsigned char SetBit(unsigned char x, unsigned char k, unsigned char b) {
   return (b ?  (x | (0x01 << k))  :  (x & ~(0x01 << k)) );
              //   Set bit to 1           Set bit to 0
}

unsigned char GetBit(unsigned char x, unsigned char k) {
   return ((x & (0x01 << k)) != 0);
}

 
int nums[16] = {0b1111110, 0b0110000, 0b1101101, 0b1111001, 0b0110011, 0b1011011, 0b1011111, 0b1110000, 0b1111111, 0b1111011, 0b1110111, 0b0011111, 0b1001110, 0b0111101, 0b1001111, 0b1000111 }; 
// a  b  c  d  e  f  g

void outNum(int num){
	PORTD = nums[num] << 1;
  	PORTB = SetBit(PORTB, 1 ,nums[num]&0x01);
}


//aFirst/Second: First range of values
//bFirst/Second: Range of values to map to
//inVal: value being mapped
unsigned int map_value(unsigned int aFirst, unsigned int aSecond, unsigned int bFirst, unsigned int bSecond, unsigned int inVal)
{
	return bFirst + (long((inVal - aFirst))*long((bSecond-bFirst)))/(aSecond - aFirst);
}

void shiftRegister(unsigned char rowCommand, unsigned char colCommand) {
	PORTC = SetBit(PORTC, 3, 0);

	for(int i = 0; i < 8; i++) {
		unsigned char output = colCommand & 0b10000000;
		
		PORTC = SetBit(PORTC, 1, (output != 0));

		PORTC = SetBit(PORTC, 2, 1);
		PORTC = SetBit(PORTC, 2, 0);

		colCommand = colCommand << 1;
	}

	for(int i = 0; i < 8; i++) {
		unsigned char output = rowCommand & 0b10000000;
		
		PORTC = SetBit(PORTC, 1, (output != 0));

		PORTC = SetBit(PORTC, 2, 1);
		PORTC = SetBit(PORTC, 2, 0);

		rowCommand = rowCommand << 1;
	}

	PORTC = SetBit(PORTC, 3, 1);
	PORTC = SetBit(PORTC, 3, 0);
}

#endif /* HEPLER_H */
