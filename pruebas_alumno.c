#include <stdlib.h>
#include <string.h>

#include "pa2m.h"
#include "src/hash.h"


void pruebas_hash_crear()
{
	hash_t *hash_1 = hash_crear(5); 

    pa2m_afirmar(hash_1 != NULL, "Se puede crear un hash con capacidad MAYOR a CAPACIDAD_MIN"); 
    pa2m_afirmar(hash_cantidad(hash_1) == 0, "Cantidad de un hash nuevo es 0");

    hash_destruir(hash_1); 

    hash_t *hash_2 = hash_crear(2); 

    pa2m_afirmar(hash_2 != NULL, "Se puede crear un hash con capacidad MENOR a CAPACIDAD_MIN"); 
    pa2m_afirmar(hash_cantidad(hash_2) == 0, "Cantidad de un hash nuevo es 0"); 

    hash_destruir(hash_2);
}

void pruebas_hash_insertar_quitar()
{
    char *claves[] = {"A1", "A2", "A3", "A4", "A5", "B1", "B2", "B3", "B4", "B5"};
    int elementos[] = {123, 234, 456, 5678, 7890, 12345};
    char *elementos_strings[] = {"pruebas", "hash", "insertar", "quitar", "con", "strings"}; 

    hash_t *hash_1 = NULL; 

    pa2m_afirmar(hash_insertar(hash_1, claves[0], &elementos[0], NULL) == NULL, "Insertar en un hash nulo se devuelve NULL");
    pa2m_afirmar(hash_quitar(hash_1, claves[0]) == NULL, "Quitar en un hash nulo se devuelve NULL");
    pa2m_afirmar(hash_cantidad(hash_1) == 0, "Cantidad de un hash nulo es NULL\n");

    hash_t *hash_2 = hash_crear(6); 
    void **anterior_2 = calloc(1, sizeof(void *)); 

    pa2m_afirmar(hash_2 != NULL, "Se crea un hash con capacidad MAYOR a CAPACIDAD_MIN");
    pa2m_afirmar(hash_cantidad(hash_2) == 0, "Cantidad de un hash nuevo es 0");

    pa2m_afirmar(hash_insertar(hash_2, NULL, &elementos[0], anterior_2) == NULL, "No puedo insertar una clave NULL en un hash válido");
    pa2m_afirmar(hash_cantidad(hash_2) == 0, "Cantidad del hash sigue sinedo 0\n");

    pa2m_afirmar(hash_insertar(hash_2, claves[0], &elementos[0], anterior_2) != NULL, "Insertar en un hash válido es distinto de NULL");
    pa2m_afirmar(hash_cantidad(hash_2) == 1, "Cantidad del hash válido es 1");
    pa2m_afirmar(hash_quitar(hash_2, claves[1]) == NULL, "Quitar un clave inexistente devuelve NULL");
    pa2m_afirmar(hash_cantidad(hash_2) == 1, "Cantidad del hash válido sigue siendo 1");
    pa2m_afirmar(hash_quitar(hash_2, claves[0]) == &elementos[0], "Puedo quitar un elemento existente de un hash válido y el elemento devuelto es correcto");
    pa2m_afirmar(hash_cantidad(hash_2) == 0, "Cantidad del hash es 0");
    pa2m_afirmar(hash_insertar(hash_2, claves[0], NULL, anterior_2) != NULL, "Puedo insertar elemento NULL");
    pa2m_afirmar(hash_cantidad(hash_2) == 1, "Cantidad del hash es 1");
    pa2m_afirmar(hash_insertar(hash_2, claves[0], &elementos[2], anterior_2) != NULL, "Puedo insertar clave repetido");
    pa2m_afirmar(hash_cantidad(hash_2) == 1, "Cantidad del hash no cambia");
    pa2m_afirmar(hash_contiene(hash_2, claves[0]) == true, "Hash contiene la clave insertada");
    pa2m_afirmar(hash_obtener(hash_2, claves[0]) == &elementos[2], "Elemento de la clave se actualiza correctamente");
    pa2m_afirmar(*anterior_2 == NULL, "Anterior es NULL");
    pa2m_afirmar(hash_quitar(hash_2, claves[0]) == &elementos[2], "Puedo quitar un elemento existente de un hash válido y el elemento devuelto es correcto");
    pa2m_afirmar(hash_cantidad(hash_2) == 0, "Cantidad del hash es 0");
    pa2m_afirmar(hash_contiene(hash_2, claves[0]) == false, "Hash ya no contiene al clave quitado\n");

    free(anterior_2); 
    hash_destruir(hash_2); 

    hash_t *hash_3 = hash_crear(8); 
    void **anterior_3 = calloc(1, sizeof(void *)); 

    hash_insertar(hash_3, claves[0], &elementos[0], anterior_3);
    hash_insertar(hash_3, claves[1], &elementos[1], anterior_3);
    hash_insertar(hash_3, claves[2], &elementos[2], anterior_3);
    hash_insertar(hash_3, claves[3], &elementos[3], anterior_3);
    hash_insertar(hash_3, claves[4], &elementos[4], anterior_3);

    pa2m_afirmar(hash_contiene(hash_3, claves[0]) == true && hash_contiene(hash_3, claves[1]) == true && 
                hash_contiene(hash_3, claves[2]) == true && hash_contiene(hash_3, claves[3]) == true && hash_contiene(hash_3, claves[4]) == true, 
                "Hash contiene los 5 elementos insertados");
    pa2m_afirmar(*anterior_3 == NULL, "Todas claves insertadas son nuevas, anterior es NULL");

    hash_insertar(hash_3, claves[2], &elementos[5], anterior_3);
    pa2m_afirmar(hash_obtener(hash_3, claves[2]) == &elementos[5], "Inserto otro elemento con una clave ya existente, se actualiza el elemento correctamente");
    pa2m_afirmar(*anterior_3 == &elementos[2], "Anterior apunta elemento al elemento viejo");
    pa2m_afirmar(hash_quitar(hash_3, claves[7]) == NULL, "Quitar una clave inexistente devuelve NULL");

    hash_quitar(hash_3, claves[0]); 
    hash_quitar(hash_3, claves[3]);
    hash_quitar(hash_3, claves[1]);

    pa2m_afirmar(hash_cantidad(hash_3) == 2, "Puedo quitar varias claves y la cantidad del hash es correcta");    
    pa2m_afirmar(hash_contiene(hash_3, claves[0]) == false && hash_contiene(hash_3, claves[3]) == false && hash_contiene(hash_3, claves[1]) == false, 
                "Hash ya no contiene a la clave quitada"); 
    pa2m_afirmar(hash_obtener(hash_3, claves[0]) == NULL && hash_obtener(hash_3, claves[3]) == NULL && hash_obtener(hash_3, claves[1]) == NULL, 
                "Obtener el elemento de una clave inexistente devuelve NULL\n"); 

    free(anterior_3); 
    hash_destruir(hash_3); 

    hash_t *hash_4 = hash_crear(3); 
    void **anterior_4 = calloc(1, sizeof(void *)); 

    hash_insertar(hash_4, claves[0], &elementos[0], anterior_4);
    hash_insertar(hash_4, claves[1], &elementos[1], anterior_4);
    hash_insertar(hash_4, claves[2], &elementos[2], anterior_4);
    hash_insertar(hash_4, claves[3], &elementos[3], anterior_4);
    hash_insertar(hash_4, claves[4], &elementos[4], anterior_4);
    hash_insertar(hash_4, claves[5], elementos_strings[0], anterior_4);
    hash_insertar(hash_4, claves[6], elementos_strings[1], anterior_4);

    pa2m_afirmar(hash_cantidad(hash_4) == 7, "Inserto muchas claves y causo un rehash");
    pa2m_afirmar(hash_insertar(hash_4, claves[5], elementos_strings[2], anterior_4) != NULL, "Puedo actualizar el elemento de una clave existente");
    pa2m_afirmar(*anterior_4 == elementos_strings[0], "Anterior es el elemento viejo");
    pa2m_afirmar(hash_obtener(hash_4, claves[5]) == elementos_strings[2], "Obtengo el elemento actualizado");

    free(anterior_4); 
    hash_destruir(hash_4); 
}

bool sumar_uno(const char *clave, void *valor, void *aux)
{
    int *v = (int *) valor; 
    (*v)++; 
    return true; 
}

bool siempre_true(const char *clave, void *valor, void *aux)
{
    return true; 
}


bool comparador(const char *clave, void *valor, void *aux)
{
    char *c = (char *) clave; 
    char *a = (char *) aux; 

    if (strcmp(c, a) == 0) {
        return false; 
    }
    return true; 
}

void pruebas_hash_iterador_interno()
{
    char *claves[] = {"A1", "A2", "A3", "A4", "A5", "B1", "B2", "B3", "B4", "B5"};
    int elementos[] = {123, 234, 456, 5678, 7890, 12345};

    hash_t *hash_1 = hash_crear(3); 
    void **anterior_1 = calloc(1, sizeof(void *)); 

    hash_insertar(hash_1, claves[0], &elementos[0], anterior_1);
    hash_insertar(hash_1, claves[1], &elementos[1], anterior_1);
    hash_insertar(hash_1, claves[2], &elementos[2], anterior_1);
    hash_insertar(hash_1, claves[3], &elementos[3], anterior_1);
    hash_insertar(hash_1, claves[4], &elementos[4], anterior_1);

    pa2m_afirmar(hash_con_cada_clave(NULL, siempre_true, NULL) == 0, "Iterador con hash nula devuelve NULL");
    pa2m_afirmar(hash_con_cada_clave(hash_1, NULL, NULL) == 0, "Iterador con función nula devuelve NULL");
    pa2m_afirmar(hash_con_cada_clave(hash_1, siempre_true, NULL) == 5, "Iterador puede recibir aux NULL");
    pa2m_afirmar(hash_con_cada_clave(hash_1, sumar_uno, NULL) == 5, "Iterador devuelve la cantidad del hash");

    int *elemento_1 = hash_obtener(hash_1, claves[0]); 
    int *elemento_2 = hash_obtener(hash_1, claves[1]);
    int *elemento_3 = hash_obtener(hash_1, claves[2]);
    int *elemento_4 = hash_obtener(hash_1, claves[3]);
    int *elemento_5 = hash_obtener(hash_1, claves[4]);
    pa2m_afirmar( *elemento_1 == 124 && *elemento_2 == 235 && *elemento_3 == 457 && *elemento_4 == 5679 && *elemento_5 == 7891, 
                    "Iterador aplica la función a cada par del hash");
    pa2m_afirmar(hash_con_cada_clave(hash_1, comparador, claves[4]) == 2, 
                    "Iterador se detiene en caso de que la función devuelva false y devuelve la cantidad correcta de elementos iterados");

    hash_quitar(hash_1, claves[3]); 
    hash_quitar(hash_1, claves[1]);
    pa2m_afirmar(hash_con_cada_clave(hash_1, siempre_true, NULL) == 3, "Quito elementos del hash y el iterador devuelve cantidad iterada correcta");
    pa2m_afirmar(hash_con_cada_clave(hash_1, comparador, claves[0]) == 2, 
                    "Iterador se detiene en caso de que la función devuelva false y devuelve la cantidad correcta de elementos iterados");


    free(anterior_1); 
    hash_destruir(hash_1); 
}

void pruebas_hash_obtener_contener()
{
    char *claves[] = {"A1", "A2", "A3", "A4", "A5", "B1", "B2", "B3", "B4", "B5"};
    int elementos[] = {123, 234, 456, 5678, 7890, 12345};

    hash_t *hash_1 = hash_crear(3); 
    hash_t *hash_2 = NULL;

    hash_insertar(hash_1, claves[0], &elementos[0], NULL);
    hash_insertar(hash_1, claves[1], &elementos[1], NULL);
    hash_insertar(hash_1, claves[2], &elementos[2], NULL);
    hash_insertar(hash_1, claves[3], &elementos[3], NULL);
    hash_insertar(hash_1, claves[4], &elementos[4], NULL);

    pa2m_afirmar(hash_obtener(hash_2, claves[0]) == NULL, "Obtener el elemento de un hash NULL devuelve NULL");
    pa2m_afirmar(hash_contiene(hash_2, claves[0]) == false, "Contiene de un hash NULL devuelve false");
    pa2m_afirmar(hash_obtener(hash_1, NULL) == NULL, "Obtener el elemento de una clave NULL devuelve NULL");
    pa2m_afirmar(hash_contiene(hash_1, NULL) == false, "Hash contiene devuelve false para una clave NULL");
    pa2m_afirmar(hash_obtener(hash_1, claves[7]) == NULL, "Obtener el elemento de una clave inexistente devuelve NULL");
    pa2m_afirmar(hash_contiene(hash_1, claves[7]) == false, "Hash contiene para una clave inexistente devuelve NULL");
    pa2m_afirmar(hash_obtener(hash_1, claves[1]) == &elementos[1], "Obtener obtiene el elemento de una clave existente");
    pa2m_afirmar(hash_contiene(hash_1, claves[1]) == true, "Hash contiene para una clave existente devuelve true");
    pa2m_afirmar(hash_obtener(hash_1, claves[4]) == &elementos[4], "Obtener obtiene el elemento de una clave existente");
    pa2m_afirmar(hash_contiene(hash_1, claves[4]) == true, "Hash contiene para una clave existente devuelve true");

    hash_quitar(hash_1, claves[4]);
    pa2m_afirmar(hash_obtener(hash_1, claves[4]) == NULL, "Quito una clave y obtener devuelve NULL");
    pa2m_afirmar(hash_contiene(hash_1, claves[4]) == false, "Hash contiene devuelve false para una clave quitada");

    hash_insertar(hash_1, claves[3], &elementos[5], NULL);
    pa2m_afirmar(hash_obtener(hash_1, claves[3]) == &elementos[5], "Actualizo el elemento de una clave y obtener devuelve el elemento actualizado");
    pa2m_afirmar(hash_contiene(hash_1, claves[3]) == true, "Hash contiene devuelve true si actualizo el elemento de una clave");

    hash_destruir(hash_1); 
}

void sumar_uno_a_todos(void *elemento)
{
    int *e = (int *) elemento; 
    (*e)++; 
}

void pruebas_hash_destruir_todo()
{
    char *claves[] = {"A1", "A2", "A3", "A4", "A5", "B1", "B2", "B3", "B4", "B5"};
    int elementos[] = {123, 234, 456, 5678, 7890, 12345};

    hash_t *hash_1 = hash_crear(3); 
    hash_t *hash_2 = hash_crear(3);

    hash_insertar(hash_1, claves[0], &elementos[0], NULL);
    hash_insertar(hash_1, claves[1], &elementos[1], NULL);
    hash_insertar(hash_1, claves[2], &elementos[2], NULL);

    hash_destruir_todo(hash_1, sumar_uno_a_todos); 
    pa2m_afirmar(elementos[0] == 124 && elementos[1] == 235 && elementos[2] == 457, 
                "La función destructora fue aplicada a todos los elementos del hash");

    hash_destruir_todo(NULL, sumar_uno_a_todos);
    hash_destruir_todo(hash_2, NULL);
}

int main()
{
	pa2m_nuevo_grupo(
		"\n======================== PRUEBAS TDA HASH ========================");

    pa2m_nuevo_grupo("\n PRUEBAS HASH CREAR");
	pruebas_hash_crear();

    pa2m_nuevo_grupo("\n PRUEBAS HASH INSERTAR Y QUITAR");
	pruebas_hash_insertar_quitar();

    pa2m_nuevo_grupo("\n PRUEBAS HASH OBTENER Y CONTENER");
	pruebas_hash_obtener_contener();

    pa2m_nuevo_grupo("\n PRUEBAS HASH ITERADOR INTERNO");
	pruebas_hash_iterador_interno();

    pa2m_nuevo_grupo("\n PRUEBAS HASH DESTRUIR TODO");
	pruebas_hash_destruir_todo();

	return pa2m_mostrar_reporte();
}
