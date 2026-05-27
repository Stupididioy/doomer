#ifndef ALLOC_H_INCLUDED
#define ALLOC_H_INCLUDED

int initalloc(size_t size);

void* Cmalloc(size_t size);
void* Crealloc(void *in, size_t newsize);
void Cfree(void *in);

#endif // ALLOC_H_INCLUDED
