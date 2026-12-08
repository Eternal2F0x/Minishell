#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "StringVector.h"

void
string_vector_init( struct StringVector *this, size_t capacity )
{
    this->capacity = capacity;
    this->size     = 0;
    this->strings  = malloc( capacity * sizeof( char * ) );
}

void
string_vector_free( struct StringVector *this )
{
    for ( int i = 0; i < (int)( this->size ); i++ ) {
        free( this->strings[i] );
    }
    free( this->strings );
}

void
string_vector_add( struct StringVector *this, const char *begin, const char *end )
{
    if ( this->capacity == this->size ) {
        size_t new_capacity = ( this->capacity == 0 ) ? 8 : this->capacity * 2;
        char **tmp          = realloc( this->strings, new_capacity * sizeof( char * ) );
        if ( tmp == NULL ) {
            return;
        }
        this->strings  = tmp;
        this->capacity = new_capacity;
    }
    if ( NULL == begin )
        this->strings[this->size++] = NULL;
    else
        this->strings[this->size++] = strndup( begin, end - begin );
}

size_t
string_vector_size( const struct StringVector *this )
{
    return this->size;
}

char *
string_vector_get( const struct StringVector *this, size_t index )
{
    return this->strings[index];
}

struct StringVector
split_line( char *line )
{
    struct StringVector tokens;
    string_vector_init( &tokens, 8 );

    char *start = NULL;  // where the current token starts. NULL if no token
    char *p     = line;
    for ( ; *p != '\0'; p++ ) {
        if ( ( start == NULL ) && !isspace( (unsigned char)*p ) ) {
            // starting a new token
            start = p;
        }
        else if ( ( start != NULL ) && isspace( (unsigned char)*p ) ) {
            string_vector_add( &tokens, start, p );
            start = NULL;
        }
    }
    if ( start != NULL ) {
        string_vector_add( &tokens, start, p );
    }
    return tokens;
}

char *
strjoinarray( char *dest, const struct StringVector *this, size_t first, size_t last, char *glue )
{
    size_t glue_length = strlen( glue );
    char * target      = dest;  // where to copy the next elements
    *target            = '\0';
    for ( size_t i = first; i < last; i++ ) {
        if ( i > first ) {  // need glue ?
            strcat( target, glue );
            target += glue_length;
        }
        strcat( target, this->strings[i] );
        target += strlen( this->strings[i] );  // move to the end
    }
    return dest;
}
