/*
 * PROGRAM NAME : DISPLAY_CONTROL.c
 * COMPLETE DATE: 2026.12.18
 * FINAL_UPDATE : 2026.12.18
 * AUTHOR       : Hailowood
 *
 * Description  :
 *              DISPALY_CONTROL.c
 */


#include "HEADER.h"
#include "DISPLAY_CONTROL.h"

/*
 * ADD :
 *	Author : Hailwood_11_12_07_42
 *	:: DISPLAY_control_part
 */
 //DIC, Intial_value in DISPLAY_CONTROL.h;


static inline void Reload_DIC(DIC* dic, uint32_t* display){
	dic->high8_1 = (*display >> 24);
	dic->high8_2 = ((*display >> 16) & 0xFF);
	dic->low8_1  = ((*display >> 8) & 0xFF); 
	dic->low8_2  = (*display & 0xFF);
}




/* show(uint32_t* display, int size)
 *
 *  Display with using Bits
 * */
void show(uint32_t* display, int size){
	DIC dic = {0};
	Reload_DIC(&dic,display);

	for(int i = 0; i< size; ++i){
		printf("%08b %08b %08b %08b \n", dic.high8_1, dic.high8_2, dic.low8_1, dic.low8_2);
		fflush(stdout);
		display++;
		Reload_DIC(&dic,display);
	}
}
/*
 * REMOVE_show(uint32_t* display)
 *
 *  Display with reset_all bits
 * */
void RESET_show(uint32_t* display){
	display[0]  = 0;
	display[1]  = 0;
	display[2]  = 0;
	display[3]  = 0;
	display[4]  = 0;
	display[5]  = 0;
	display[6]  = 0;
	display[7]  = 0;
	display[8]  = 0;
	display[9]  = 0;
}
/* game_factor
 *
 * Todo :
 *  -make the set_map_function(DISPLYA);  <- inital_done
 *  -make the MERGE_map() bit or calculator <- done
 *                  - add : switch-case_
 *  -make the check usable move with map_bit  
 *                  -
 *
 *
 *
 *
 *
 * */
void SET_map(uint32_t* DISPLAY){
    DISPLAY[0] = 0x02080810U;
    DISPLAY[1] = 0x3A69E9D6U;
    DISPLAY[2] = 0x08202104U;
    DISPLAY[3] = 0x6FAFAF7DU;
    DISPLAY[4] = 0x20008040U;
    DISPLAY[5] = 0xBBFEBFEEU;
    DISPLAY[6] = 0x02022010U;
    DISPLAY[7] = 0x7EFAEFF7U;
    DISPLAY[8] = 0x40080800U;
    DISPLAY[9] = 0x1FE3E3FEU;
}

static inline int CHECK_USABLE_map(uint32_t* display, Initial_value* Iv){
    if(((display[(Iv->line)%10] | Iv->move)^(display[(Iv->line)%10])) != 0x00000000U) return 1;
    return 0;
}

int MERGE_map(uint32_t* display, Initial_value* Iv ){
    int line = (Iv->line)%10;
    
    switch(line){
        case 0 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[0] |= Iv->move;
            break;
        case 1 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[1] |= Iv->move;
            break;
        case 2 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[2] |= Iv->move;
            break;
        case 3 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[3] |= Iv->move;
            break;
        case 4 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[4] |= Iv->move;
            break;
        case 5 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[5] |= Iv->move;
            break;
        case 6 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[6] |= Iv->move;
            break;
        case 7 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[7] |= Iv->move;
            break;
        case 8 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[8] |= Iv->move;
            break;
        case 9 :
            if(CHECK_USABLE_map(display, Iv) == 0) goto END;
            display[9] |= Iv->move;
            break;
        default :
            perror("none case \n");
            break;
    }
    return 1;
    END:
        return 0;
}
void initial_function(uint32_t* display, Initial_value* Iv){
    printf("[test] _initial_first map\n");

    Iv->line = 0; Iv->move = 2147483648;
    SET_map(display);
    MERGE_map(display, Iv);
    sleep(5);
    printf("\033[H");
}

/* Determinate_Collection_of_functions */

void CHECK_usable_movement(uint32_t* DISPLAY, Initial_value* Iv){
	if(!MERGE_map(DISPLAY, Iv)){ // need to initial_function
       printf("\033[2J");
       initial_function(DISPLAY, Iv);
       } // exchange "BDISPLAY[IV.line] = Iv.move" to MERGE_map(DISPLAY, Iv);
    show(DISPLAY, Iv->size);
};
