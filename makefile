CC = gcc

simples: utils.c lexico.l sintatico.y
	flex -o lexico.c lexico.l
	bison -Werror=conflicts-sr -Werror=conflicts-rr -v -d -o sintatico.c sintatico.y
	$(CC) $(CPPFLAGS) $(CFLAGS) sintatico.c $(LDFLAGS) -o simples

.PHONY: limpa
limpa:
	rm -f lexico.c sintatico.c sintatico.h sintatico.output simples
