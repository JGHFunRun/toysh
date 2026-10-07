/* input.c: Convert text into tokens
 *
 * Copyright (C) 2026 JGHFunRun
 *
 * This file is part of ToySH - JGHFunRun's Toy Shell
 *
 * This program is free software, licensed under the MIT license. You may
 * distribute and/or modify it according to the terms of the MIT license.
 */

#include "input.h"

#include "errors.h"

#include <assert.h>
#include <stdlib.h>

void initInputFromFile(Input *input, FILE *fp) {
	input->from = INPUT_FROM_FILE;
	input->fp = fp;
	//initSString(&input->sbuf);
	input->pos = 0;
	input->c_tmp = '\0';
}

void initInputFromString(Input *input, char const *buf) {
	input->from = INPUT_FROM_STRING;
	input->str = buf;
	input->pos = 0;
	input->c_tmp = '\0';
}

static int nextCharFromFile(Input *input) {
	assert(input->from == INPUT_FROM_FILE);

	return getc(input->fp);
}

static int nextCharFromString(Input *input) {
	eprintf("%s() unimplemented!", __func__);
	exit(1);
}

int nextChar(Input *input) {
	if (input->c_tmp != '\0') {
		char c = input->c_tmp;
		input->c_tmp = '\0';
		return c;
	}

	switch (input->from) {
		case INPUT_FROM_FILE:
			return nextCharFromFile(input);
		case INPUT_FROM_STRING:
			return nextCharFromString(input);
	}

	eprintf("%s(), %s line %d", __func__, __FILE__, __LINE__);
	exit(1);
}

void unnextChar(Input *input, char c) {
	assert(input->c_tmp == '\0');

	input->c_tmp = c;
}
