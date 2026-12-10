#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void inpopr(char* code, int mem_size) {
	char* mem = calloc(mem_size, 1);
	char** loops = malloc(sizeof(char*));
	if (!code || !mem || !loops)
	{
		free(mem);
		free(loops);
		return;
	}
	uint32_t ptr = 0;
	uint32_t loop_id = 0, loo_num = 0;
	unsigned char inp = 1;

	while (*code) {
		if (inp)
		{
			if (*code == '<') {
				if (ptr - 1 < 0) ptr = 0;
				else ptr--;
			}
			else if (*code == '>') {
				if (ptr + 1 >= mem_size) {
					char* tmp = realloc(mem, ptr + 2);
					if (!tmp) break;
					memset(tmp + mem_size, 0, ptr + 2 - mem_size);
					mem_size = ptr + 2;
					mem = tmp;
				}
				ptr++;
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
		else if (*code == '[') loo_num++;
		else if (*code == ']') if (!loo_num) inp = 1; else loo_num--;
		++code;
	}
	free(mem);
	free(loops);
}
void main() {
	int g = 6;
	char code[] = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
	inpopr(&code, 1);
}