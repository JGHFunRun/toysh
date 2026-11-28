/* lexer.c: Convert text into tokens
 *
 * Copyright (C) 2025 JGHFunRun
 *
 * This file is part of ToySH - JGHFunRun's Toy Shell
 *
 * This program is free software, licensed under the MIT license. You may
 * distribute and/or modify it according to the terms of the MIT license.
 */

#include "lexer.h"

#include "charsets.h"
#include "filemgmt.h"

#include <assert.h>
#include <errno.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum ProcResult {
	/// @brief Current character could be delimited if the next character is
	/// `EOF`.
	PROC_DELIMABLE,
	/// @brief A new character is absolutely needed to finish this Token.
	///
	/// If there is no more input (ie `EOF` reached), this will indicate an
	/// error in the input.
	PROC_UNDELIMABLE,

	/// Current character corresponds to a different TokType
	PROC_DELIM_FIRST,
	/// Current character must be last in Token
	PROC_END_TOK,

	/// Current character could not fit in any context
	PROC_CHAR_INVAL,
	PROC_ERROR,
} ProcRes;

//void initLexer(LexerState *lexer, Input *input) {
//	memcpy(&lexer->input, input, sizeof(Input));
//}

void initTok(Token *tok) {
	tok->type = TOK_UNDETERMINED;
	initSString(&tok->str);
}

static bool tryAppendChar(Token *tok, char c, TokType tt) {
	if (tok->type == TOK_UNDETERMINED)
		tok->type = tt;

	if (tok->type == tt) {
		ssappend(&tok->str, c);
		return true;
	} else {
		return false;
	}
}

// TODO: Oh God, the spaghetti... it's coming...
/// @brief Lexes until the next token is determined. On success, returns `tok->type`.
TokType nextTok(Input *input, Token *tok) {
	bool amidst_comment = false;
	bool tok_delimable = true;

	enum {
		QUOT_NONE,
		QUOT_SQ,
		QUOT_DQ,
	} quot_stat = QUOT_NONE;

	enum {
		ESC_NONE,
		ESC_AWAIT,
	} esc_stat = ESC_NONE;

	initTok(tok);

	for (int c; (c = nextChar(input)) != EOF;) {
		if (amidst_comment) {
			assert(tok->type == TOK_UNDETERMINED);
			assert(tok_delimable);
			assert(quot_stat == QUOT_NONE);

			if (isInCharset(&newline_chars, c)) {
				//amidst_comment = false;
				assert(tryAppendChar(tok, c, TOK_NEWLINE));
				break;
			} else {
				continue;
			}
		}

		if (esc_stat == ESC_AWAIT) {
			assert(tryAppendChar(tok, c, TOK_LITERAL));
			esc_stat = ESC_NONE;
			continue;
		}

		if (quot_stat == QUOT_SQ) {
			if (c == '\'')
				quot_stat = QUOT_NONE;
			else
				assert(tryAppendChar(tok, c, TOK_LITERAL));

			continue;
		}

		if (quot_stat == QUOT_DQ) {
			if (c == '"') {
				quot_stat = QUOT_NONE;
				continue;
			}

			if (c == '\\') {
				esc_stat = ESC_AWAIT;
				continue;
			}

			assert(tryAppendChar(tok, c, TOK_LITERAL));
			continue;
		}

		if (c == '#') {
			assert(tok_delimable);

			if (tok->type != TOK_UNDETERMINED) {
				unnextChar(input, c);
				break;
			} else {
				amidst_comment = true;
				continue;
			}
		}

		if (isInCharset(&whitespace_chars, c)) {
			assert(tok_delimable);

			if (tok->type != TOK_UNDETERMINED) {
				//unnextChar(input, c);
				break;
			} else {
				continue;
			}
		}

		if (isInCharset(&newline_chars, c)) {
			if (!tryAppendChar(tok, c, TOK_NEWLINE)) {
				unnextChar(input, c);
			}

			break;
		}

		if (c == '\'') {
			quot_stat = QUOT_SQ;
			continue;
		}

		if (c == '"') {
			quot_stat = QUOT_DQ;
			continue;
		}

		if (c == '\\') {
			esc_stat = ESC_AWAIT;
			continue;
		}

		assert(tryAppendChar(tok, c, TOK_LITERAL));
	}

	if (tok->type != TOK_UNDETERMINED) {
		return tok_delimable ? tok->type : TOK_BAD_EOF;
	}

	tok->type = TOK_EOF;

	return TOK_EOF;
}

#define STR_TOK_TYPE(TOK_TYPE) \
	case TOK_TYPE: \
		return (#TOK_TYPE)

/// @brief Returns human-readable name of \p tt
char const *stringifyTokType(TokType tt) {
	switch (tt) {
		STR_TOK_TYPE(TOK_UNDETERMINED);
		STR_TOK_TYPE(TOK_NEED_MORE);

		STR_TOK_TYPE(TOK_LITERAL);
		STR_TOK_TYPE(TOK_NEWLINE);

		STR_TOK_TYPE(TOK_EOF);

		STR_TOK_TYPE(TOK_ERROR);
		STR_TOK_TYPE(TOK_UNMATCHABLE);
		STR_TOK_TYPE(TOK_BAD_EOF);

		// I wish GCC could give a warning about incomplete enum matches
		default:
			eprintf("\nUnknown TokType during stringification: %d.\n", tt);
			exit(3);
	}
}

/// @brief Print a human-readable representation of \p tok to \p fp. Does not
/// print a newline character at the end.
///
/// @param fp `FILE*` to print to
/// @param tok `Token` to print
int fprintTok(FILE *fp, Token const *tok) {
	return fprintf(fp, "(%s, '%s')",
	               stringifyTokType(tok->type), tok->str.buf);
}

/// @brief Prints human-readable name of \p tok to `stderr`.
/// See `fprintTok()` for more details.
int eprintTok(Token const *tok) {
	return fprintTok(stderr, tok);
}

/// @brief Prints human-readable name of \p tok to `stdout`.
/// See `fprintTok()` for more details.
int printTok(Token const *tok) {
	return fprintTok(stdout, tok);
}
