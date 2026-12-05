/* 
 * PROGRAMM : proc_file_size.c
 * Author : Hailowood
 * COMPLETE DATE : 2026_12_5
 *
 * Description : 
 *   A lightweight C utility that calculates the total size of a process.
 * */


#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h> 

int main(int argc, const char* argv[]) {
    // if argument count is less than 2.
    if(argc < 2) goto Error_argc;
    
    struct stat st;
    const char* path = argv[1]; 
    
    if (stat(path, &st) == -1) {
        perror("stat failed");
        return EXIT_FAILURE;
    }
    
    // print the result of FILE_SIZE.
    printf("FILE_SIZE : %jd bytes\n", (intmax_t)st.st_size);
    return 0;

    Error_argc :
        perror("error \n"); return EXIT_FAILURE;
}

