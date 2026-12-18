/*
 * make a bit !!! goto control!!!!!
 *
 *
 * use the unsigned int: 4byte!!!
 *
 *
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *	0000 0000 0000 0000 0000 0000 0000 0000
 *
 *
 * PROGRAM NAME : BYTE_DISPLAY
 * COMPLETE DATE: 2026.11.07
 * FINAL_UPDATE : 2026.11.21
 * AUTHOR       : Hailowood
 *
 * Description  : 
 * 		if push the keyborad's (h,j,k,l), it will show Display with Bits. 
 *		h is left,
 *		j is up, 
 *		k is down,
 *		l is right;
 * 
 *
*/


#include "HEADER.h"
#include "TERMINAL_SET.h"
#include "DISPLAY_CONTROL.h"


/*
 * ADD :
 * 	while(fgetc(stdin) == 'Q')
 * 	JUMP : 104,106,107,108
 *	Author : Hailwood_11_8_00_36
 *	:: I think it needs terminal_control_part.
 *
 *	change_ while(1);
 *	:: terminal_ANSI_control_
 *
 *	change_ if(read(STDIN_FILENO, &KBD, 1))
 *	:: remove the input buffer.
 *
 *
 *	add_ using struct Initial_value and conditional statement.
 *	:: ..
 */
int main(int argc,const char* argv[]){
	uint32_t DISPLAY[10] = {0};
	Initial_value Iv = {
		.size = sizeof(DISPLAY)/ sizeof(DISPLAY[0]),
		.line = 0,
		.move = 2147483648,
		.ch = 0,
		.KBD = 0
	
	
	};

	// seting (0,0) of DISPLAY
    initial_function(DISPLAY,&Iv);


    //end
	enableRawMode();
	printf("\033[H");
	show(DISPLAY, Iv.size);

	
	while (1) {
		 if(read(STDIN_FILENO, &(Iv.KBD), 1)){
			 
			 if(Iv.KBD =='q'){break;}
      		 Iv.ch = (uint8_t)Iv.KBD;
        	 printf("\033[H\033[?25l");
			 fflush(stdout);
			 
			 
			 if (Iv.ch == 0x68 && ((Iv.move << 1) != 0x00)) {
				                 Iv.move <<= 1;
                                 CHECK_usable_movement(DISPLAY, &Iv);
				                 printf("104\033[K\n");
        	         } else if (Iv.ch == 0x6A ) {
                                --Iv.line;
				                Iv.line = (Iv.line >=0 && Iv.line <Iv.size) ? Iv.line: ++Iv.line;
                                CHECK_usable_movement(DISPLAY, &Iv);
        	                    printf("106\033[K\n");
        	         } else if (Iv.ch == 0x6B) {
				                ++Iv.line;
				                Iv.line = (Iv.line >=0 && Iv.line <Iv.size) ? Iv.line : --Iv.line;
                                CHECK_usable_movement(DISPLAY, &Iv);
        	                    printf("107\033[K\n");
        	         } else if (Iv.ch == 0x6C &&((Iv.move >> 1) != 0x00)) {
				                Iv.move >>= 1;
                                CHECK_usable_movement(DISPLAY, &Iv);
                                printf("108\033[K\n");
        	         } else {
				                Iv.line = 0;Iv.move =  2147483648;
				                SET_map(DISPLAY);
        	                    fputs("[Warning!] inner_error\033[K\n", stderr); //An ERROR occurs when using independent keys h,j,k,I. 
        	         }
		         usleep(50000);
		         }
		 else{
			 fputs("outter_error\033[K\n", stderr);
		 	 break;
		 }
        	  
	}
return 0;
}
