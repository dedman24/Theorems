#ifndef ALLOC_H_INCLUDED
#define ALLOC_H_INCLUDED

// simple allocators written in C.

// the following allocators are provided:
//    arena           normal arena allocator.
//    earena          extendable arena allocator; after it runs out of arena space it allocates a second arena.
// the difference between arenas and earenas for the end user is that earenas always return memory, while arenas can fail once full.
//    'always' unless one tries to allocate more than the maximum arena size.
// perhaps one doesn't know exactly when their arena will become 'full', but they still want the benefits with traditional arena allocators.
// a normal arena allocator occupies 24B on 64-bit systems (half on 32-bit) while an earena occupies at least 56B.
//
// the following 4 functions exist for any given allocator:
//    destroy         destroys allocator context.
//    init            initialises allocator constext.
//    alloc           allocates some memory.
//    free            frees some memory (if normal allocator) or all of memory (if arena allocator).

// ON SAFETY:
// 'safe' operation of arena allocators is always permitted.

#include "stddef.h"             // size_t.
#include "stdlib.h"             // malloc, free.

// non-expandable arena.
typedef struct{
  void* mem;
  size_t s_curr;
  size_t cap_curr;
} alloc_arenaT;

void alloc_arena_destroy(alloc_arenaT* const restrict arena);                             // destroys arena.
void alloc_arena_init(alloc_arenaT* const restrict arena, const size_t s_arena);          // initialises arena.
void* alloc_arena_alloc(alloc_arenaT* const restrict arena, const size_t toalloc);        // allocates memory from arena.
void alloc_arena_free(alloc_arenaT* const restrict arena);                                // frees all memory from arena, usable in next allocation.

// expandable arena.
typedef struct{
  void** mem;             // arr of ptrs to arena memory.
  size_t s_curr;          // size of current arenas.
  size_t cap_curr;        // capacity of current arena.
  size_t curr;            // current arena idx.
  size_t cnt;             // total No. of arenas.
  size_t s_arena;         // how much to allocate for each new arena
} alloc_earenaT;

void alloc_earena_destroy(alloc_earenaT* const restrict arena);                           // destroys arena.
void alloc_earena_init(alloc_earenaT* const restrict arena, const size_t s_arena);        // initialises arena.
void* alloc_earena_alloc(alloc_earenaT* const restrict arena, const size_t toalloc);      // allocates memory from arena.
void alloc_earena_free(alloc_earenaT* const restrict arena);                              // frees all contents of arena, stuff can be reallocated again. no need to call arena_init.

#endif

#ifdef ALLOC_IMPLEMENTATION

// normal arena.

void alloc_arena_destroy(alloc_arenaT* const restrict arena){
  free(arena->mem);
}

void alloc_arena_init(alloc_arenaT* const restrict arena, const size_t s_arena){
  arena->mem = malloc(s_arena);
  arena->s_curr = 0;
  arena->cap_curr = s_arena;
}

void* alloc_arena_alloc(alloc_arenaT* const restrict arena, const size_t toalloc){
  if(arena->s_curr + toalloc >= arena->cap_curr)
    return NULL;
  void* const curr = (char*)arena->mem + arena->s_curr;
  arena->s_curr += toalloc;
  return curr;
}

void alloc_arena_free(alloc_arenaT* const restrict arena){
  arena->s_curr = 0;
}

// extendable arena

void alloc_earena_destroy(alloc_earenaT* const restrict arena){
  for(size_t i = 0; i <= arena->curr; i++)
    free(arena->mem[i]);
  free(arena->mem);
}

void alloc_earena_init(alloc_earenaT* const restrict arena, const size_t s_arena){
  arena->mem = malloc(sizeof *arena->mem);
  arena->mem[0] = malloc(s_arena);

  arena->s_curr = 0;
  arena->cap_curr = s_arena;

  arena->curr = 0;
  arena->cnt = 1;

  arena->s_arena = s_arena;
}

void* alloc_earena_alloc(alloc_earenaT* const restrict arena, const size_t toalloc){
  if(arena->s_curr + toalloc >= arena->cap_curr){
    if(toalloc > arena->s_arena) return NULL;
    arena->s_curr = toalloc;
    arena->curr++;

    if(arena->cnt <= arena->curr){
      arena->cnt *= 2;
      arena->mem = realloc(arena->mem, arena->cnt*sizeof *arena->mem);
    }
    arena->mem[arena->curr] = malloc(arena->s_arena);

    return arena->mem[arena->curr];
  }
  void* const curr = (char*)arena->mem[arena->curr] + arena->s_curr;
  arena->s_curr += toalloc;
  return curr;
}

void alloc_earena_free(alloc_earenaT* const restrict arena){
  arena->s_curr = 0;
  arena->curr = 0;
}


#endif
