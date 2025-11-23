
CC = g++
SRCS = asembler.cpp section.cpp directive_handlers.cpp instruction_handlers.cpp a_parser.tab.c lex.yy.c symbols.cpp
HEADERS = section.h directive_handlers.h instruction_handlers.h symbols.h

asembler: $(SRCS) $(HEADERS) a_parser.y a_lexer.l
	bison -d a_parser.y
	flex a_lexer.l
	$(CC) $(SRCS) -o $@ 