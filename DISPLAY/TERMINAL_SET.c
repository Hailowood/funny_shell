/*
 * PROGRAM NAME : TERMINAL_SET.c
 * COMPLETE DATE: 2026.12.18
 * FINAL_UPDATE : 2026.12.18
 * AUTHOR       : Hailowood
 *
 * Description  :
 *              TERMINAL_SET
 */

#include "TERMINAL_SET.h"
/*
 * ADD :
 *	Author : Hailwood_11_12_07_42
 *	:: terminal_control_part.
 */
struct termios orig_termios;


/*
 * DESCRIPTION :
 *	Author : Hailwood_11_12_07_42
 *	:
 * 	it overcomes terminal setting. (ex), trace the output. )
 */
void disableRawMode(){
	printf("\033[?25h");
	fflush(stdout);
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}



/*
 * DESCRIPTION :
 *	Author : Hailwood_11_12_07_42
 *	:
 *	it changes terminal setting(ex), don't trace the output.)
 */
void enableRawMode(){
	tcgetattr(STDIN_FILENO,&orig_termios);
	atexit(disableRawMode);

	struct termios raw = orig_termios;
	
	raw.c_lflag &= ~(ECHO | ICANON);
	raw.c_cc[VMIN] = 1;
	raw.c_cc[VTIME] = 0;

	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
	
	printf("\033[2J");
	fflush(stdout);
}
