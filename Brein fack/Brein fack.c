#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>


void inpopr(char* code,int mem_size, int loop_num) {
	char* mem = calloc(mem_size,1);
	char** loops = malloc(sizeof(char*));\
	if (!code||!mem||!loops) return;
	uint32_t ptr = 0,;
	uint32_t loop_id = 0;
	uint32_t l = 0;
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
				if (!mem[ptr]) inp = 0;
				else {
					realloc(loops, (loop_id + 1) * sizeof(char*));
					loops[loop_id++] = code;
				}
			}
			else if (*code == ']') {
				if (mem[ptr]) code = loops[loop_id - 1];
				else loop_id--;
			}
		}
		else if (*code == '[')l++;
		else if (*code == ']')if (!l) inp = 1; else l--;
		++code;
	}
	free(mem);
}
void main() {
	int g = 6;
	char code[] = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
	inpopr(&code, 90,5);
}