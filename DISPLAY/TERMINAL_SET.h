/*
 * PROGRAM NAME : TERMINAL_SET.h
 * COMPLETE DATE: 2026.12.18
 * FINAL_UPDATE : 2026.12.18
 * AUTHOR       : Hailowood
 *
 * Description  :
 *              TERMINAL_SET
 */


#include "HEADER.h"
/*
 *	 terminal_control_part.
 */
// struct termios orig_termios;


/*
 * 	it overcomes terminal setting. (ex), trace the output. )
 */
void disableRawMode();



/*
 *	it changes terminal setting(ex), don't trace the output.)
 */
void enableRawMode();
