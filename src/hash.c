#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "hash.h"

#define FACTOR_CARGA_MAXIMO 0.7
#define CAPACIDAD_MIN 3

typedef struct nodo {
    char *clave; 
    void *valor; 
    struct nodo *siguiente; 
} nodo_t; 

struct hash {
    nodo_t **vector; 
    size_t capacidad; 
    size_t cantidad; 
}; 


hash_t *hash_crear(size_t capacidad)
{
    hash_t *hash_nuevo = calloc(1, sizeof(hash_t)); 

    if (!hash_nuevo)
        return NULL; 

    capacidad = (capacidad < CAPACIDAD_MIN) ? CAPACIDAD_MIN : capacidad; 
    
    hash_nuevo->capacidad = capacidad; 
    hash_nuevo->vector = calloc(1, capacidad * sizeof(nodo_t *)); 
	return hash_nuevo;
}

unsigned int funcion_hash(const char *str) 
{
    unsigned int hash = 5381;
    int i = 0;
    
    while (str[i] != '\0') {
        hash = (hash * 33) ^ ((unsigned int) str[i]);
        i++;
    }
    
    return hash; 
}

nodo_t *par_clave_valor_crear(const char *clave, void *valor) 
{
    nodo_t *par_nuevo = calloc(1, sizeof(nodo_t)); 

    if (!par_nuevo)
        return NULL; 

    par_nuevo->clave = (char *) clave;
    par_nuevo->valor = valor; 
    par_nuevo->siguiente = NULL; 
    return par_nuevo; 
}

hash_t *rehash(hash_t *hash) 
{
    hash_t *hash_nuevo = hash_crear(hash->capacidad*2); 

    if (!hash_nuevo)
        return NULL; 

    for (int posicion = 0; posicion < hash->capacidad; posicion++) {
        nodo_t *actual = hash->vector[posicion]; 
        while(actual) {

            hash_nuevo = hash_insertar(hash_nuevo, actual->clave, actual->valor, NULL); 
            actual = actual->siguiente;
        }
    }
    hash_t hash_aux = *hash; 
    *hash = *hash_nuevo;
    *hash_nuevo = hash_aux; 
    hash_destruir(hash_nuevo); 

    // nodo_t **vector_viejo = hash->vector; 
    // hash->vector = malloc((hash->capacidad*2) * sizeof(nodo_t *)); 
    // hash->capacidad *= 2; 
    // hash->cantidad = 0; 

    // for (int posicion = 0; posicion < hash->capacidad; posicion++) {
    //     nodo_t *actual = vector_viejo[posicion]; 
    //     while(actual) {
    //         hash_insertar(hash, actual->clave, actual->valor, NULL); 
    //         actual = actual->siguiente;
    //     }
    // }
    // free(vector_viejo); 
    return hash; 
}


hash_t *hash_insertar(hash_t *hash, const char *clave, void *elemento,
		      void **anterior)
{
	if (!hash || !clave)
		return NULL;

    float factor_carga = (float) (hash->cantidad + 1) / (float) hash->capacidad; 

    if (factor_carga > FACTOR_CARGA_MAXIMO) {
        hash_t *rehasheado = rehash(hash);
        
        if (!rehasheado)
            return NULL; 

        hash = rehasheado; 
    }

    size_t posicion = (size_t) (funcion_hash(clave) % hash->capacidad);

    if (!hash->vector[posicion]) {
        nodo_t *par = par_clave_valor_crear(clave, elemento); 

        if (!par)
            return hash; 
        
        if (anterior)
            *anterior = NULL; 

        hash->vector[posicion] = par; 
        hash->cantidad++;
        return hash; 
    }

    nodo_t *actual = hash->vector[posicion]; 
    while (actual) {
 
        if (strcmp(actual->clave, clave) == 0) {
            if (anterior)
                *anterior = actual->valor; 
            actual->valor = elemento; 
            return hash; 
        }
        actual = actual->siguiente; 
    }

    nodo_t *par = par_clave_valor_crear(clave, elemento); 

    if (!par)
        return hash; 

    par->siguiente = hash->vector[posicion]; 
    hash->vector[posicion] = par; 
    if (anterior)
        *anterior = NULL; 
    hash->cantidad++;

	return hash;
}

void *hash_quitar(hash_t *hash, const char *clave)
{
	if (!hash || !clave || !hash_contiene(hash, clave))
		return NULL;

	size_t posicion = (size_t) funcion_hash(clave) % hash->capacidad; 

    nodo_t *actual = hash->vector[posicion];
    nodo_t *nodo_quitado = NULL; 
    void *elemento_quitado = NULL; 

    if (strcmp(actual->clave, clave) == 0) {
        hash->vector[posicion] = actual->siguiente; 
        elemento_quitado = actual->valor; 
        hash->cantidad--; 
        free(actual); 
        return elemento_quitado; 
    }

    while (actual->siguiente) {
        if (strcmp(actual->siguiente->clave, clave) == 0)  {
            elemento_quitado = actual->siguiente->valor;  
            nodo_quitado = actual->siguiente; 
            actual->siguiente = actual->siguiente->siguiente; 
            hash->cantidad--;  
            free(nodo_quitado); 
            return elemento_quitado; 
        }
        actual = actual->siguiente;
    }
    return NULL; 
}

void *hash_obtener(hash_t *hash, const char *clave)
{
	if (!hash || !clave)
		return NULL;

    size_t posicion = (size_t) funcion_hash(clave) % hash->capacidad; 

    if (!hash->vector[posicion])
        return NULL; 
    
    nodo_t *actual = hash->vector[posicion];
    while (actual) {
        if (strcmp(actual->clave, clave) == 0)  {
            return actual->valor; 
        }
        actual = actual->siguiente;
    }
	return NULL;
}

bool hash_contiene(hash_t *hash, const char *clave)
{
	if (!hash || !clave)
		return NULL;

    if (hash_obtener(hash, clave)) {
        return true; 
    }
	return false;
}

size_t hash_cantidad(hash_t *hash)
{
	if (!hash)
		return 0;
	return hash->cantidad;
}

void hash_destruir(hash_t *hash)
{
	hash_destruir_todo(hash, NULL);
}

void hash_destruir_todo(hash_t *hash, void (*destructor)(void *))
{
	if (!hash)
		return;
    
    nodo_t *actual = NULL; 
    nodo_t *actual_siguiente = NULL; 

    for (int posicion = 0; posicion < hash->capacidad; posicion++) {
        actual = hash->vector[posicion]; 

        if (!actual)
            continue; 

        actual_siguiente = actual->siguiente; 
        while(actual_siguiente) {
            if (destructor) 
                destructor(actual->valor); 
            free(actual);
            hash->cantidad--; 
            actual = actual_siguiente; 
            actual_siguiente = actual_siguiente->siguiente;         
        } 
        if (destructor)
            destructor(actual->valor); 
        free(actual); 
        hash->cantidad--; 
    }

    free(hash->vector); 
	free(hash);
}

size_t hash_con_cada_clave(hash_t *hash,
			   bool (*f)(const char *clave, void *valor, void *aux),
			   void *aux)
{
	size_t n = 0;
    bool resultado = true; 

	if (!hash || !f)
		return n;

    for (int posicion = 0; posicion < hash->capacidad; posicion++) {
        nodo_t *actual = hash->vector[posicion]; 
        while(actual) {
            resultado = f(actual->clave, actual->valor, aux); 
            n++;
            if (!resultado)
                return n;  
            actual = actual->siguiente;
        }
    }

	return n;
}
