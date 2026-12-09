#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
void inpopr(char* code,int mem_size) {
	char* mem = malloc(mem_size);
	uint32_t ptr = 0;
	while (code) {
		if (code == '<') {
			if (ptr - 1 < 0) { ptr = 0; }
			else { ptr--; }
		}
		if (code == '>') {
			if (ptr + 1 >= mem_size) { ptr = mem_size - 1; }
			else { ptr++; }
		}
		if (code == '+') {
			mem[ptr]++;
		}
		if (code == '-') {
			mem[ptr]--;
		}
		code++;
	}
	free(mem);
}