/*
 * apc/sources/C/split_input.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger.
 */

#include <stdio.h>
#include <string.h>

#define MAXINPUTLINE 16384
#define AVERAGE_CHARACTERS_PER_LINE 18

int  max_lines = 10000;
char basename[1024];
char suffix[100];

char filename[2048];
FILE *input_fd;
FILE *output_fd;
char line[MAXINPUTLINE];

int  tail_count = 0;
int  line_count = 0;
int  status;

main(argc, argv)
  int argc;
  char **argv;
{
  int i;

  for (i = 1; i < argc && argv[i][0] == '-'; i++) {
    switch (argv[i][1]) {
      case 'm':
        if (strcmp(argv[++i],"unlimited") == 0) {
	  printf("0\n");
	  exit(0);
	}
        status = sscanf( argv[i], "%d", &max_lines );
	if ((status != 1) || (max_lines < 1)) {
	  fprintf(stderr, "Invalid max-line specification: %s\n", argv[i]);
	  exit(-1);
	}
	break;
      case 'n':
	strcpy( basename, argv[++i] );
        break;
      case 's':
	strcpy( suffix, argv[++i] );
	break;
      case '\0':
	goto args_done;
      default:
	fprintf(stderr, "Unknown command line argument: %s\n", argv[i]);
	exit(-1);
      }
  }
args_done:
  if (i+1 != argc) {
    fprintf(stderr, "Usage: split_input [-m #] [-n basename] [-s suffix] [input]\n" );
    exit(-1);
  }

  if (strcmp(argv[i],"-") == 0)
    input_fd = stdin;
  else {
    input_fd = fopen(argv[i], "r");
    if (input_fd == 0) {
      fprintf(stderr, "Could not open input: %s\n", argv[i]);
      exit(-1);
    }
  }

  fseek(input_fd, 0L, 2);
  if (ftell(input_fd) <= max_lines * AVERAGE_CHARACTERS_PER_LINE) {
    printf("0\n");
    exit(0);
  }
  rewind(input_fd);

  sprintf( filename, "%s.as_%d.%s", basename, tail_count, suffix );
  output_fd = fopen( filename, "w" );
  if (output_fd == 0) {
    fprintf(stderr, "Could not open output: %s\n", filename);
    exit(-1);
  }

  while (fgets(line, MAXINPUTLINE, input_fd)) {
#if MIPS
    if (line_match(line," # split")) {
#else
    if (line_match(line,"# split")) {
#endif
      if (line_count >= max_lines) {
	tail_count++;
	line_count = 0;
	fclose(output_fd);
	sprintf( filename, "%s.as_%d.%s", basename, tail_count, suffix );
	output_fd = fopen( filename, "w" );
	if (output_fd == 0) {
	  fprintf(stderr, "Could not open output: %s\n", filename);
	  exit(-1);
	}
      }
    }
    else {
      line_count++;
      fputs(line, output_fd);
    }
  }

  fclose(input_fd);
  fclose(output_fd);

  printf( "%d\n", tail_count );
  exit(0);
}

int line_match(line,string)
  char *line;
  char *string;
{
  while (*string != 0) {
    if (*line++ != *string++)
      return 0;
  }
  return 1;
}
