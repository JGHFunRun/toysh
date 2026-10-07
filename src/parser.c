/* parser.c: Convert tokens into an AST
 *
 * Copyright (C) 2025 JGHFunRun
 *
 * This file is part of ToySH - JGHFunRun's Toy Shell
 *
 * This program is free software, licensed under the MIT license. You may
 * distribute and/or modify it according to the terms of the MIT license.
 */

#include "parser.h"

#include "errors.h"

void initParser(ParserState *parser) {
	//initLexer(&parser->lexer);
}

void parseLine(ParserState *parser, Input *input) {
	TokType tt;

	do {
		Token tok;

		tt = nextTok(input, &tok);

		eprintf("New token: ");

		eprintTok(&tok);
		eprintf("\nnextTok() => %s\n\n", stringifyTokType(tt));
	} while (tt != TOK_EOF && tt != TOK_BAD_EOF);
}
