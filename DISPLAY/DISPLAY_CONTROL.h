/*
 * PROGRAM NAME : DISPLAY_CONTROL.h
 * COMPLETE DATE: 2026.12.18
 * FINAL_UPDATE : 2026.12.18
 * AUTHOR       : Hailowood
 *
 * Description  :
 *              DISPALY_CONTROL.h
 */


#include "HEADER.h"


/*
 * ADD :
 *	Author : Hailwood_11_12_07_42
 *	:: DISPLAY_control_part.
 */
typedef struct{
	uint8_t high8_1;
	uint8_t high8_2;
	uint8_t low8_1;
	uint8_t low8_2;
}DIC; // Display_Interface_Control;
static inline void Reload_DIC(DIC* dic, uint32_t* display);


typedef struct{
	int size;
	int line;
	uint32_t move;
	uint8_t ch;
	char KBD;

}Initial_value; // game cursor_information

/* show(uint32_t* display, int size)
 *
 *  Display with using Bits
 */
void show(uint32_t* display, int size);

/*
 * REMOVE_show(uint32_t* display)
 *
 *  Display with reset_all bits
 */
void RESET_show(uint32_t* display);



/* game_factor
 *
 * Todo :
 *  -make the set_map_function(DISPLYA);  <- inital_done
 *  -make the MERGE_map() bit or calculator <- done
 *                  - add : switch-case_
 *  -make the check usable move with map_bit  
 *                  -
 *
 * */
void SET_map(uint32_t* DISPLAY);
static inline int CHECK_USABLE_map(uint32_t* display, Initial_value* Iv);
int MERGE_map(uint32_t* display, Initial_value* Iv );
void initial_function(uint32_t* display, Initial_value* Iv);
void CHECK_usable_movement(uint32_t* DISPLAY, Initial_value* Iv);
