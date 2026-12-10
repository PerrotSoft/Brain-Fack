#include <stdio.h>
#define _CRT_SECURE_NO_WARNINGS

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct bbf{
	char* mem;
	char** loops;
	uint32_t ptr;
	uint32_t loop_id;
	uint32_t loop_num;
	uint32_t mem_size;
	unsigned char inp;
}bbf_t;

void free_bbf(bbf_t* s) {
	if (!s) return;
	free(s->mem);
	free(s->loops);
	s->mem = NULL;
	s->loops = NULL;
	s->ptr = 0;
	s->loop_id = 0;
	s->loop_num = 0;
	s->inp = 0;
}

bbf_t init(int mem_size) {
	bbf_t b;
	b.mem = calloc(mem_size, 1);
	b.loops = malloc(sizeof(char*));
	if (!b.mem || !b.loops) 
	{
		free_bbf(&b);
		b.inp = 2;
		return b;
	}
	b.ptr = 0;
	b.loop_id = 0;
	b.loop_num = 0;
	b.inp = 1;
	b.mem_size = mem_size;
	return b;
}

void interpret(char* code, bbf_t b) {
	if (!code) return;

	while (*code) {
		if (b.inp)
		{
			if (*code == '<') {
				if (b.ptr - 1 < 0) b.ptr = 0;
				else if (b.ptr > 0) b.ptr--;
			}
			else if (*code == '>') {
				if (b.ptr + 1 >= b.mem_size) {
					char* tmp = realloc(b.mem, b.ptr + 2);
					if (!tmp) break;
					memset(tmp + b.mem_size, 0, b.ptr + 2 - b.mem_size);
					b.mem_size = b.ptr + 2;
					b.mem = tmp;
				}
				b.ptr++;
			}
			else if (*code == '+') b.mem[b.ptr]++;
			else if (*code == '-') b.mem[b.ptr]--;
			else if (*code == '.') putchar(b.mem[b.ptr]);
			else if (*code == ',') b.mem[b.ptr] = getchar();
			else if (*code == '[') {
				if (!b.mem[b.ptr]) b.inp = 0;
				else {
					char** ltmp = realloc(b.loops, (b.loop_id + 1) * sizeof(char*));
					if (!ltmp) break;
					b.loops = ltmp;
					b.loops[b.loop_id++] = code;
				}
			}
			else if (*code == ']') {
				if (b.mem[b.ptr]) code = b.loops[b.loop_id - 1];
				else b.loop_id--;
			}
		}
		else if (*code == '[') b.loop_num++;
		else if (*code == ']') if (!b.loop_num) b.inp = 1; else b.loop_num--;
		++code;
	}
}
char* compiler(char* code, uint32_t mem_size) {
	char* code_text = malloc(1);
	uint32_t code_size=0;
	while (*code)
	{
		if (*code == '>') {
			code_size += 8;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "prt++;\n");
		}
		if (*code == '<') {
			code_size += 8;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "prt--;\n");
		}
		if (*code == '+') {
			code_size += 13;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "mem[prt]++;\n");
		}
		if (*code == '-') {
			code_size += 13;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "mem[prt]--;\n");
		}
		if (*code == '.') {
			code_size += 20;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "putchar(mem[prt]);\n");
		}
		if (*code == ',') {
			code_size += 23;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "mem[ptr] = getchar();\n");
		}
		if (*code == '[') {
			code_size += 18;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "while(mem[ptr]) {\n");
		}
		if (*code == ']') {
			code_size += 2;
			code_text = realloc(code_text, code_size);
			sprintf(code_text, "%s%s", code_text, "}\n");
		}
		code++;
	}
	char* ct = malloc(150+code_size);
	sprintf(ct, "#include <stdio.h>\
#include <stdint.h>\
#include <stdlib.h>\n\
void main(){\
	uint32_t prt = 0;\
	char* mem = malloc(%d);\n%s\
	free(mem);\
}", mem_size,code_text);
}

void run(char* code, uint32_t mem_size) {
	bbf_t g = init(mem_size);
	interpret(code, g);
	free_bbf(&g);
}

int main(void) {
	char code[] = "+[+++++++++++[>+++++++++++<-]>----.[-]<+++++++++++[>++++++++++<-]>+++++.[-]<++++++++++[>++++++++++<-]>+.[-]<+++++++++++[>++++++++++<-]>++++.[-]<++++++++[>++++++++<-]>.[-]<++++++++++[>++++++++++<-]>--.[-]<++++++++++[>++++++++++<-]>++.[-]<++++++++[>+++++++<-]>++.[-]<+++++++++++[>+++++++++++<-]>+++++.[-]<++++++[>++++++<-]>.[-]<++++[>++++++++<-]>.[-]<,----------[++++++++++,----------]++++++++++[>++++++++++<-]>--.[-]<++++++++++[>++++++++++<-]>---.[-]<+++++++++++[>++++++++++<-]>+++++.[-]<++++++++++[>++++++++++<-]>++++.[-]<++++++++[>+++++++<-]>++.[-]<++++[>++++++++<-]>.[-]<++++++++++[>++++++++++<-]>-.[-]<+++++++++++[>++++++++++<-]>+.[-]<+++++++++++[>++++++++++<-]>-.[-]<+++++++++++[>++++++++++<-]>-.[-]<++++++++++[>++++++++++<-]>---.[-]<+++++++++++[>++++++++++<-]>.[-]<++++++++++[>++++++++++<-]>.[-]<++++[>++++++++<-]>.[-]<+++++++++++[>++++++++++<-]>.[-]<+++++++++++[>++++++++++<-]>+.[-]<+++++++++++[>++++++++++<-]>++++++.[-]<++++[>++++++++<-]>.[-]<++++++++++[>++++++++++<-]>++.[-]<+++++++++++[>++++++++++<-]>+.[-]<+++++++++++[>+++++++++++<-]>----.[-]<+++++++++++[>++++++++++<-]>.[-]<++++++++++[>++++++++++<-]>.[-]<++++++++++.[-]+]";
	run(code, 1);
	printf(compiler(code, 39));

	return 0;
}