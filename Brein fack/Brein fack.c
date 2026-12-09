#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct loop {
	char* prt_code;
	uint32_t ptr_if;
} loop_t;

void inpopr(char* code,int mem_size, int loop_num) {
	if (!code) return;
	char* mem = malloc(mem_size);
	loop_t* loops = malloc(loop_num*sizeof(loop_t));
	uint32_t ptr = 0;
	uint32_t loop_id = 0;
	unsigned char inp = 1;
	while (*code) {
		if (inp)
		{
			if (*code == '<') {
				if (ptr - 1 < 0) ptr = 0; 
				else ptr--; 
			}
			else if (*code == '>') {
				if (ptr + 1 >= mem_size) { ptr = mem_size - 1; }
				else { ptr++; }
			}
			else if (*code == '+') mem[ptr]++;
			else if (*code == '-') mem[ptr]--;
			else if (*code == '.') putchar(mem[ptr]);
			else if (*code == ',') mem[ptr] = getchar();
			else if (*code == '[') {
				if (!ptr) inp = 0;
				loops[loop_id].ptr_if = ptr;
				loops[loop_id++].prt_code = code + 1;
			}
			else if (*code == ']') { 
				if (ptr) code = loops[loop_id - 1].prt_code;
				else loop_id--;
			}
		}
		else if (*code == ']') inp = 1;
		++code;
	}
	free(mem);
}
void main() {
	char code[] = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
	inpopr(&code, 900,5);
}