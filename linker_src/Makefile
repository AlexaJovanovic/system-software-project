
CC = g++
SRCS = linker.cpp file_reading.cpp l_parser.tab.c lex.yy.c l_symbols.cpp l_sections.cpp
HEADERS = file_reading.h l_parser.tab.h l_symbols.h l_sections.h

linker: $(SRCS) $(HEADERS) l_parser.y l_lexer.l
	bison -d l_parser.y
	flex l_lexer.l
	$(CC) $(SRCS) -o $@ 