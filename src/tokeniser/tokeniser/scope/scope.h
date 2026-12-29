#ifndef TH_TOKENISER_SCOPE_H_INCLUDED
#define TH_TOKENISER_SCOPE_H_INCLUDED

// handles scoping stuff.

#include "ctx.h"                    // actual scope stuff.
#include "../ctx.h"
#include "../state.h"
#include "../../../common/ast/ctx.h"
#include "../../../common/variables/name.h"
#include "../../../common/linking/vfastbst/vfastbst_str.h"
#include "../../../common/linking/vfastbst/vfastbst_128.h"

// stdlib includes.
#include "alloca.h"                 // EVIL stack allocation.

struct th_tokeniser_scopeS{
  vfastextT internal;
  th_ast_idT curr_id;
};

typedef struct{
  th_astT* program;                 // actual program.
  th_tokT* ops;                     // \ state needed by tokeniser algorithm.
  th_nameT* values;                 // /
  vfastbst_strT names;              // names of operands.
  vfastbst_128T nodes;              // AST nodes used for CSE.
  th_tokeniser_stateE state;        // state of tokeniser algorithm at curr scope lvl.
} th_tokeniser_scope__entryT;

// initialises scope data.
static void th_tokeniser_scope_init(th_tokeniser_scopeT* const restrict scope){
// program scope.
  th_tokeniser_scope__entryT entry = {
    .program = th_ast_init_program(0, 0, scope),
    .ops     = vfastarr_init(sizeof *entry.ops),
    .values  = vfastarr_init(sizeof *entry.values),
    .names   = VFASTBST_STR_INIT,
    .nodes   = VFASTBST_128_INIT,
    .state   = TH_TOKENISER_STATE_INIT
  };
  vfastbst_str_put(&entry.names, th_type__string, strlen(th_type__string), TH_TYPE__TYPE);

// no more than 8 scopes; rarely do programs indent much deeper than this, so this is already a plenty conservative figure.
  vfastext_init_explicit(&scope->internal, 1, 8, sizeof(th_tokeniser_scope__entryT));
  memcpy(scope->internal.arr, &entry, sizeof entry);
// '1' because '0' is used as special placeholder for nothing.
  scope->curr_id = 1;
}

// destroys scope, returns program of last scope.
static th_astT* th_tokeniser_scope_destroy(th_tokeniser_scopeT* const restrict scope){
  th_astT* const prog0 = ((th_tokeniser_scope__entryT*)scope->internal.arr)[0].program;
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[0].program = NULL;
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));

  for(size_t i = 0; i < c_scopes; i++){
    th_tokeniser_scope__entryT* const entry = &((th_tokeniser_scope__entryT*)scope->internal.arr)[i];
    vfastarr_destroy(entry->ops);
    vfastarr_destroy(entry->values);

    vfastbst_str_destroy(&entry->names);
    vfastbst_128_destroy(&entry->nodes);
  }

  vfastext_destroy(&scope->internal);
  return prog0;
}

static size_t th_tokeniser_scope_countof(th_tokeniser_scopeT* const restrict scope){
  return vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
}

static void th_tokeniser_scope_inc(th_tokeniser_scopeT* const restrict scope){
  th_tokeniser_scope__entryT entry = {
    .program = th_ast_init_program(0, 0, scope),
    .ops     = vfastarr_init(sizeof *entry.ops),
    .values  = vfastarr_init(sizeof *entry.values),
    .names   = VFASTBST_STR_INIT,
    .nodes   = VFASTBST_128_INIT,
    .state   = TH_TOKENISER_STATE_INIT
  };

  vfastext_append(&scope->internal, &entry, sizeof entry);
}

static bool th_tokeniser_scope_dec(
  th_tokeniser_scopeT* const restrict scope, th_tokeniserT* const restrict tokeniser,
  rcT* const restrict path, th_error_ctxT* const restrict err
){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  if(c_scopes <= 1) return false;

  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;
// shorthand names.
  th_astT** a_ast = e_scopes[c_scopes - 2].program->data.program.program; 
  th_tokT* a_ops = e_scopes[c_scopes - 2].ops;
  th_nameT* a_val = e_scopes[c_scopes - 2].values;
  if(!vfastarr_size(e_scopes[c_scopes - 1].ops) && !vfastarr_size(e_scopes[c_scopes - 1].values))
    a_ast = vfastarr_append(a_ast, &e_scopes[c_scopes-1].program, sizeof *a_ast);
  else{
    th_tokeniser_dispatch(NULL, TH_TOK__SEMICOLON, 0, tokeniser, path, err);
    a_val = vfastarr_append(a_val, &e_scopes[c_scopes - 1].program, sizeof *a_val);
    e_scopes[c_scopes - 2].state = e_scopes[c_scopes - 2].state & ~TH_TOKENISER__UNARY_ALLOWED | TH_TOKENISER__PREV_WAS_NAME;
  }
// cleans up stuff.
  vfastarr_destroy(e_scopes[c_scopes - 1].ops);
  vfastarr_destroy(e_scopes[c_scopes - 1].values);
  vfastbst_str_destroy(&e_scopes[c_scopes - 1].names);
  vfastbst_128_destroy(&e_scopes[c_scopes - 1].nodes);
  vfastext_remove(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return true;
}


static size_t th_tokeniser_scope_ops_sizeof(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return vfastarr_size(((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops);
}

static size_t th_tokeniser_scope_ops_countof(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return vfastarr_elcnt(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops,
    sizeof(th_tokT)
  );
}

static void th_tokeniser_scope_ops_push(th_tokeniser_scopeT* const restrict scope, th_tokT op){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops = vfastarr_append(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops,
    &op, sizeof op
  );
}

// returns TH_TOK__NONE on failure, op otherwise.
static th_tokT th_tokeniser_scope_ops_pull(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokT op;
  if(!vfastarr_pop(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops,
    &op, sizeof op
  ))
    return TH_TOK__NONE;
  return op;
}

// returns TH_TOK__NONE on failure, op otherwise.
static th_nameT th_tokeniser_scope_ops_top(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokT op;
  if(!vfastarr_top(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops,
    &op, sizeof op
  ))
    return TH_TOK__NONE;
  return op;
}

static void th_tokeniser_scope_ops_remove(th_tokeniser_scopeT* const restrict scope, const size_t c_elems){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  vfastarr_remove(((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].ops, c_elems*sizeof(th_tokT));
}


static size_t th_tokeniser_scope_values_sizeof(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return vfastarr_size(((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values);
}

static size_t th_tokeniser_scope_values_countof(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return vfastarr_elcnt(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values,
    sizeof(th_nameT)
  );
}

static void th_tokeniser_scope_values_push(th_tokeniser_scopeT* const restrict scope, th_nameT value){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values = vfastarr_append(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values,
    &value, sizeof value
  );
}

// returns 0 on failure, id otherwise.
static th_nameT th_tokeniser_scope_values_pull(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_nameT value;
  if(!vfastarr_pop(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values,
    &value, sizeof value
  ))
    return 0;
  return value;
}

// returns 0 on failure, id otherwise.
static th_nameT th_tokeniser_scope_values_top(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_nameT value;
  if(!vfastarr_top(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values,
    &value, sizeof value
  ))
    return 0;
  return value;
}

static void th_tokeniser_scope_values_top_write(th_tokeniser_scopeT* const restrict scope, const th_nameT value){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const level = &((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1];
  const size_t c_values = vfastarr_elcnt(level->values, sizeof *level->values);
  level->values[c_values-1] = value;
}

static void th_tokeniser_scope_values_remove(th_tokeniser_scopeT* const restrict scope, const size_t c_elems){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  vfastarr_remove(((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].values, c_elems*sizeof(th_nameT));
}


static size_t th_tokeniser_scope_program_sizeof(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return vfastarr_size(((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].program->data.program.program);
}

static size_t th_tokeniser_scope_program_countof(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return vfastarr_elcnt(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].program->data.program.program,
    sizeof(th_tokT)
  );
}


static void th_tokeniser_scope_program_push(th_tokeniser_scopeT* const restrict scope, th_astT* node){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].program->data.program.program = vfastarr_append(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].program->data.program.program,
    &node, sizeof node
  );
}

// returns NULL on failure, node otherwise.
static th_astT* th_tokeniser_scope_program_pull(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_astT* node;
  if(!vfastarr_pop(
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].program->data.program.program,
    &node, sizeof node
  ))
    return NULL;
  return node;
}

// extracts lowest scope's program.
static th_astT* th_tokeniser_scope_program_extract(th_tokeniser_scopeT* const restrict scope){
  th_tokeniser_scope__entryT* const e_scopes = &((th_tokeniser_scope__entryT*)scope->internal.arr)[0];
  th_astT* const program0 = e_scopes->program;
  e_scopes->program = th_ast_init_program(0, 0, scope);
  return program0;
}


// searches for name by string, returns 0 on error.
static th_nameT th_name_search(
  th_tokeniser_scopeT* const restrict scope,
  const char* const restrict key, const size_t s_key
){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;

  for(size_t i = 0; i < c_scopes; i++){
    const th_nameT seek = vfastbst_str_search(&e_scopes[i].names, key, s_key);
    if(seek)
      return seek;
  }
  return 0;
}

// searches for name, creates nameT if it doesn't find any.
// returns nameT.
static th_nameT th_name_add(
  th_tokeniser_scopeT* const restrict scope, th_variable_ctxT* const restrict variables,
  const char* const restrict key, const size_t s_key,
  const th_variable_stateT state
){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;

  for(size_t i = 0; i < c_scopes - 1; i++){
    const th_nameT obj = vfastbst_str_search(&e_scopes[i].names, key, s_key);
    if(obj) return obj;
  }

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&e_scopes[c_scopes - 1].names, key, s_key);
  if(*curr_node)
    return (*curr_node)->obj;

  const th_nameT id = th_variable_name(variables, scope);
  *curr_node = vfastbst_str_node_init(key, s_key, id);
  th_variable_add(variables, id, key, s_key, NULL, state);
  return id;
}

// searches for name, creates nameT if it doesn't find any.
// returns nameT.
static th_variableT* th_name_add__var(
  th_tokeniser_scopeT* const restrict scope, th_variable_ctxT* const restrict variables,
  const char* const restrict key, const size_t s_key,
  const th_variable_stateT state
){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;

  for(size_t i = 0; i < c_scopes - 1; i++){
    const th_nameT obj = vfastbst_str_search(&e_scopes[i].names, key, s_key);
    if(obj) return th_variable_search(variables, obj);
  }

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&e_scopes[c_scopes - 1].names, key, s_key);
  if(*curr_node)
    return th_variable_search(variables, (*curr_node)->obj);

  const th_nameT id = th_variable_name(variables, scope);
  *curr_node = vfastbst_str_node_init(key, s_key, id);
  return th_variable_add(variables, id, key, s_key, NULL, state);
}

// adds name alias to given variable.
// returns 0 if successful, proper name if it isn't.
static th_nameT th_name_alias(
  th_tokeniser_scopeT* const restrict scope,
  const char* const restrict key, const size_t s_key, const th_nameT aliased
){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;

  vfastbst_str_nodeT** const restrict curr_node = vfastbst_str_put_half(&e_scopes[c_scopes - 1].names, key, s_key);
  if(*curr_node)
    return (*curr_node)->obj;
  *curr_node = vfastbst_str_node_init(key, s_key, aliased);
  return 0;
}


// puts element to ast at fixed level.
static void th_tokeniser_scope_ast_put(th_tokeniser_scopeT* const restrict scope, const size_t curr_level, const uint32_t key[4], void* const restrict node){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;
  vfastbst_128_put(&e_scopes[curr_level].nodes, key, node);
}

// heavily reliant on the assumption that a th_ast_idT == uint32_t underneath.
// returns NULL if it doesn't find anything.
static th_astT* th_tokeniser_scope_ast_search(th_tokeniser_scopeT* const restrict scope, const uint32_t key[4]){
const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  th_tokeniser_scope__entryT* const e_scopes = scope->internal.arr;

  vfastbst_str_nodeT** restrict curr_node = NULL;
  for(size_t i = 0; i < c_scopes; i++){
    th_astT* seek = vfastbst_128_search(&e_scopes[i].nodes, key);
    if(seek)
      return seek;
  }
  return NULL;
}


// sets tokeniser state to explict value.
static void th_tokeniser_scope_state_set(th_tokeniser_scopeT* const restrict scope, const th_tokeniser_stateE value){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state = value;
}

// returns true if state & operand is not 0, false otherwise
static bool th_tokeniser_scope_state_test(th_tokeniser_scopeT* const restrict scope, const th_tokeniser_stateE operand){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return (((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state & operand) != 0;
}

// state = state & operand.
static void th_tokeniser_scope_state_and(th_tokeniser_scopeT* const restrict scope, const th_tokeniser_stateE operand){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state &= operand;
}

// state = state | operand.
static void th_tokeniser_scope_state_or(th_tokeniser_scopeT* const restrict scope, const th_tokeniser_stateE operand){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state |= operand;
}

// state = state & operand0 | operand1.
static void th_tokeniser_scope_state_andor(th_tokeniser_scopeT* const restrict scope, const th_tokeniser_stateE operand0, const th_tokeniser_stateE operand1){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state = 
    ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state & operand0 | operand1;
}


// if name is encountered within `let` statement belonging to type of what's being declared, then it has to be tagged with TH_VARSTATE__FUNCTION.
static th_variable_stateT th_tokeniser_scope_varstate_get(th_tokeniser_scopeT* const restrict scope){
  const size_t c_scopes = vfastext_countof(&scope->internal, sizeof(th_tokeniser_scope__entryT));
  return ((th_tokeniser_scope__entryT*)scope->internal.arr)[c_scopes-1].state & TH_TOKENISER__LET? TH_VARSTATE__FUNCTION: TH_VARSTATE__NONE;
}

#endif
