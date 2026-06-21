/*---------------------------------------------------------------------------*\
**$Author$
**$Date$ 
**$Revision$
**$URL$
\*---------------------------------------------------------------------------*/

#ifndef __GRAMMAR_Y_H
#define __GRAMMAR_Y_H

#include <thrcode.h>
#include <strpool.h>
#include <cexceptions.h>

typedef enum {
  COMPILER_OK = 0,
  COMPILER_UNRECOVERABLE_ERROR,
  COMPILER_COMPILATION_ERROR,
  COMPILER_FILE_SEARCH_ERROR,

  last_COMPILER_ERROR
} compiler_error_t;

typedef enum {
  IMPORT_ALL = 0,
  IMPORT_VAR,
  IMPORT_CONST,
  IMPORT_TYPE,
  IMPORT_FUNCTION,

  last_IMPORT_KEYWORD
} import_keyword_t;

typedef enum {
  AT_NONE = 0,          // unhandled or irrelevant cases
  AT_COPY_TO_ROOT,      // a = b;                          copy assignment to root
  AT_COPY_TO_COMPONENT, // a.component = b;  or a[i] = b;  copy assignment to component
  AT_MOVE_TO_ROOT,      // a <- b;                         move operation to root
  AT_MOVE_TO_COMPONENT, // a.component <- b; or a[i] <- b; move operation to component
} assignment_type_t;

THRCODE *new_thrcode_from_file( char *filename, char **include_paths,
                                cexception_t *ex );

THRCODE *new_thrcode_from_string( char *program, char **include_paths,
                                  cexception_t *ex );

STRPOOL *current_compiler_strpool( void );

void compiler_printf( cexception_t *ex, char *format, ... );

int compiler_yy_error_number( void );
void compiler_yy_reset_error_count( void );

void compiler_yy_debug_on( void );
void compiler_yy_debug_off( void );
void compiler_memleak_debug_on( void );

#endif
