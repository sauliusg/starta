/*---------------------------------------------------------------------------*\
**$Author$
**$Date$ 
**$Revision$
**$URL$
\*---------------------------------------------------------------------------*/

#ifndef __ENODE_H
#define __ENODE_H

typedef struct ENODE ENODE;

#include <tnode.h>
#include <dnode.h>
#include <cexceptions.h>

typedef enum {
    EF_NONE          = 0x00,
    EF_RETURN_VALUE  = 0x01,
    EF_GUARDING_ARG  = 0x02,
    EF_HAS_ERRORS    = 0x04,
    EF_VARADDR_EXPR  = 0x08,
    EF_IS_CONSTANT   = 0x10,
    EF_IS_ZERO       = 0x20,

    // Flags used for shared keyword semantics.
    // No more than one flag must be on at a time from these 5 keyword flags.
    EF_IS_READONLY   = 0x40,
    EF_IS_IMMUTABLE  = 0x80,
    EF_IS_UNALIASED  = 0x100,
    EF_IS_LOCAL      = 0x200,
    EF_IS_MUTABLE    = 0x400,
    EF_IS_READLOCAL  = 0x800, // used for 'local readonly' combination

    EF_IS_FINAL = 0x1000, /* Final variables can only be assigned once (keyword idea from Java) */

    // This flag is set for enodes that represent variables.
    // TODO: It's unclear if EF_VARADDR_EXPR was supposed to be used for this purpose, because in 'a = b',
    // 'b' enode does not have EF_VARADDR_EXPR, when both a and b are reference variables.
    EF_IS_VARIABLE = 0x2000,
    
    // Set on for ENODE produced from 'new A' expression
    EF_IS_NEWLY_ALLOCATED_VALUE = 0x4000,

    /* Address of an explicitly immutable slot in a writable array. */
    EF_IS_REPLACEABLE_IMMUTABLE_SLOT = 0x8000,
} enode_flag_t;

void dispose_enode( ENODE *volatile *node );

void delete_enode( ENODE* node );

ENODE *enode_make_type_to_element_type( ENODE *enode );

ENODE *enode_make_type_to_array_type( ENODE *enode, TNODE *base_type,
                                      cexception_t *ex );

ENODE *enode_make_type_to_addressof( ENODE *enode, cexception_t *ex );

ENODE *enode_insert_replacement_type( ENODE *enode,
                                      TNODE * volatile *replacement );

ENODE *enode_replace_type( ENODE *enode, TNODE *replacement );

TNODE *enode_type( ENODE *enode );

// returns enode->value.variable
DNODE *enode_variable( ENODE *enode );

// returns enode->variable
DNODE *enode_reference_variable( ENODE *enode );

ENODE *enode_next( ENODE *enode );

int enode_size( ENODE *enode );

ENODE *enode_set_flags( ENODE *enode, enode_flag_t flags );

ENODE *enode_reset_flags( ENODE *enode, enode_flag_t flags );

int enode_has_flags( ENODE *enode, enode_flag_t flags );

int enode_count_total_shared_state_keyword_flags( enode_flag_t flags );

ENODE *enode_set_has_errors( ENODE *enode );

int enode_has_errors( ENODE *enode );

enode_flag_t enode_flags( ENODE *enode );

int enode_is_varaddr( ENODE *enode );

int enode_is_guarding_retval( ENODE *enode );

int enode_is_reference( ENODE *expr );

int enode_is_value_type(ENODE *expr);

int enode_is_immutable( ENODE * expr );

ENODE* enode_append( ENODE *head, ENODE *tail );

ENODE *share_enode( ENODE *enode );

ENODE *new_enode( cexception_t *ex );

ENODE *new_enode_typed( TNODE *volatile *tnode, cexception_t *ex );

ENODE *new_enode_return_value( TNODE *retval_tnode, cexception_t *ex );

ENODE *new_enode_guarding_arg( cexception_t *ex );

void enode_append_from_dnode_keyword_flags( ENODE *enode, DNODE *dnode );

void enode_append_to_dnode_keyword_flags( ENODE *enode, DNODE *dnode );

void enode_append_enode_keyword_flags( ENODE *target, ENODE *source );
void enode_apply_array_element_qualifier( ENODE *enode, dnode_flag_t qualifier );

void enode_reset_all_keyword_flags( ENODE *enode );

ENODE *new_enode_varaddr_expr( DNODE *var_dnode, cexception_t *ex );

void enode_append_element_type( ENODE *enode, TNODE *volatile *base );

void enode_list_push( ENODE **ptr_list, ENODE *enode );

ENODE *enode_list_pop( ENODE **ptr_list );

void enode_list_drop( ENODE **ptr_list );

void enode_list_swap( ENODE **ptr_list );

#define foreach_enode( NODE, LIST ) \
   for( NODE = LIST; NODE != NULL; NODE = enode_next( NODE ))

void enode_print_allocated(void);
void enode_print_allocated_to_stderr(void);
void enode_fprint_allocated( FILE *fp );

void enode_set_dnode_variable( ENODE *enode, DNODE *dnode );

#endif
