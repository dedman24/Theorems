#ifndef TH_TOKENISER_STATE_H_INCLUDED
#define TH_TOKENISER_STATE_H_INCLUDED

// tokeniser is a state machine; perhaps this introduces technical debt, but I like it :DDD.

typedef enum{
    TH_TOKENISER__NONE           =  0,
// rough diagram of state machine.
// TH_TOKENISER__UNARY_ALLOWED --names-> TH_TOKENISER__PREV_WAS_NAME
//              |               <--ops---                  ^ (through names)
//              \-closed bracket---> TH_TOKENISER__NONE --/
  TH_TOKENISER__PREV_WAS_NAME  = (1<<0),
  TH_TOKENISER__UNARY_ALLOWED  = (1<<1),
  TH_TOKENISER__FOR            = (1<<2),
  TH_TOKENISER__WHILE          = (1<<3),
  TH_TOKENISER__CSE            = (1<<4),        // performs Common Subexpression Elimination with this set, doesn't if unset.
  TH_TOKENISER__LET            = (1<<5),        // sets all created variables with `TH_VARSTATE__FUNCTION`.
  TH_TOKENISER__ENUM           = (1<<6),        // all unknown names, instead of faulting, are used to create new variables.

  TH_TOKENISER_STATE_INIT      = TH_TOKENISER__UNARY_ALLOWED
} th_tokeniser_stateE;

#endif
