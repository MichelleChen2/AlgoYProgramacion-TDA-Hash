<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

## Algoritmos y Progamación II - 1C2023

### TDA Hash: Michelle Chen - 105506 - mchen@fi.uba.ar

- Para compilar:

```bash
gcc src/*.c pruebas_alumno.c -std=c99 -Wall -Wconversion -Wtype-limits -pedantic -Werror -02 -g -o pruebas_alumno
```

- Para ejecutar:

```bash
./pruebas_chanutron
./pruebas_alumno
```

- Para ejecutar con valgrind:
```bash
valgrind --leak-check=full --track-origins=yes --show-reachable=yes --error-exitcode=2 --show-leak-kinds=all --trace-children=yes ./p
```
---
##  Funcionamiento

Se implementa una **TABLA DE HASH ABIERTA** con sus funciones básicas. 

### Estructuras Hash y Nodo

Se creó la estructura `nodo_t` que contiene una clave del tipo `char *`, ya que de acuerdo al enunciado las claves son cadenas de caracteres. Además, contiene un valor del tipo `void *`, no se sabe de qué tipo son los elementos que el usuario guarda. Como es hash abierto, la estructura `nodo_t` contienie la dirección al siguiente nodo, ya que en caso de colisión se enlazan los nodos. 

Se creó una estructura `hash_t` que guarda la tabla del tipo de dato `nodo_t **`, un vector de punteros que apuntan a datos del tipo `nodo_t`. Además, contiene la capacidad y la cantidad de claves guardadas en el vector. Teniendo la capacidad y la cantidad se obtiene facilmente el `factor de carga`. 

### hash_crear

La función `hash_crear` recibe como parametro una capacidad y devuelve un puntero al hash.  

Sea crea un hash del tipo de dato `hash_t` pidiendo memoria con `calloc`, si falla `calloc` devuelvo `NULL`. Si la capacidad dada es memor que `CAPACIDAD_MIN` que en este caso es 3 actualizo la capacidad a 3. Cargo la capacidad a la variable `capacidad` del hash creado. 

Pido memoria con `calloc` para el vector `nodo_t **vector` que debe tener la el tamaño de la `capacidad` dada multiplicado por el tamaño de cada `nodo_t *`. Si falla `calloc` devuelvo `NULL`, en caso contrario, devuelvo el puntero al hash creado. 

### par_clave_valor_crear

La función recibe una clave del tipo `const char*` y un valor del tipo `void *` y devuelve un puntero al nodo del tipo `nodo_t *`. 

Pide memoria con `malloc`, si falla el pedido de memoria devuelve `NULL`. 

Pide memoria con `malloc` del largo de la clave + 1, el + 1 es para `\0`. Después copia la clave dada con `strcpy` a la direcicón de la memoria pedida. Asi no se me modifica la clave almacenada en el nodo en caso de que el usuario modifique la suya. 

Devuelvo el puntero al nodo del tipo `nodo_t *`. 

### hash_insertar

Evalúo si la función el hash recibido y la clave dada para insertar son `NULL`, si alguno de los es `NULL` devuelvo `NULL`. 

Calculo el factor de carga haciendo `(cantidad de claves almacenadas en el hash + 1)/(capacidad del hash)` así evalúo si el factor de carga excede al `FACTOR_CARGA_MAXIMO` suponiendo de que ya almacené el par `<clave, valor>` nuevo. 

Si el factor de carga es mayor al `FACTOR_CARGA_MAXIMO` entonces debería realizar `rehash` antes de insertar el nuevo par. 

Como el procedimiento de rehashear un hash implica agrandar la capacidad del hash original pidiendo más memoria, el pedido de memoria podría fallar, así que creo una nueva variable `hash_t *rehasheado` para el hash devuelto por la función `rehash`. Evalúo si es `NULL`, si no lo es, actualizo la original haciendo `hash = rehasheado`. 

Calculo la posición de la tabla en la que debe ser guardada esta clave nueva usando el valor dado aplicando la `funcion_hash` a la clave % la capacidad de la tabla.

Si en la posición obtenida no hay pares ya almacenados enlazo el nuevo par e incremento la cantidad. 

Si en la posición obtenida hay otros pares enlazados, entonces recorro los pares con un `while` en caso que encuentre un par con igual clave, actualizo el elemento con el nuevo elemento, si no, enlazo el nuevo par al final de la lista. 

Devuelvo el hash. 

### Rehash

Cuando el factor de carga es mayor al `FACTOR_CARGA_MAXIMO` debería realizar un `rehash`. Esta función recibe un hash y devuelve el hash rehasheado. 

Pido memoria con la función `hash_crear` para un hash nuevo con capacidad `capacidad original * 2`, si falla, devuelvo `NULL`. 

Recorro el hash viejo y voy insertando los pares del hash viejo al hash nuevo utilizando la función `hash_insertar`. Hago un swap de punteros entre el hash viejo y el hash nuevo para que el puntero que apuntaba al viejo ahora apunte al nuevo. Y destruyo el hash nuevo con la función `hash_destruir` que ahora apunta al viejo. 

Devuelvo el hash. 

### hash_quitar 

Si es hash o la clave es `NULL` o la función `hash_contiene` devuelve `false`, la función no hace nada y devuelve `NULL`.

Busco la posición de la tabla en la que debe estar guardada el par a quitar haciendo `funcion_hash(clave) % hash->capacidad`. Si el par en la posición calculada es el par a quitar, apunto `vector[posicion]` a su siguiente y libero la memoria reservada para la clave y el nodo con `free`. Decremento la cantidad en 1 y devuelve el elemento del nodo quitado. 

Si el par en `vector[posicion]` no es el par buscado, entonces recorro los pares de la lista hasta el par anterior al par a quitar. Apunto al siguiente del par anterior a su siguiente siguiente. Decremento la cantidad. Libero la clave y el nodo a quitar con `free` y devuelvo el elemento del nodo quitado. 

### hash_obtener 

Calculo la posición de la misma manera que en las funciones anteriores usando la `funcion_hash` y `cantidad`. 

Recorro la lista apuntada por `vector[posicion]` y comparo las claves de los pares con `strcmp`, si `strcmp` devuelve 0 significa que las claves son iguales y devuelve el elemento asociado a la clave. 

Si recorrí hasta el final de la lista entonces no encontré al par requerido. Devuelvo `NULL`. 

### hash_contiene

Uso `hash_obtener`. si la función `hash_obtener` no devuelve `NULL` entonces existe el par en la tabla, devuelve `true`, en caso contrario, devuelvo `false`. 

### hash_destruir_todo

Recorro toda la tabla. Si `vector[posicion]` no es `NULL` significa que tengo pares enlazados, entonces recorro cada uno de los nodos de esas listas. Si hay `destructor` aplico el `destructor` al elemento del nodo, y después libero la clave y el nodo con `free`. 

Como recorro la lista preguntando si existe `nodo_siguiente` debería evaluar al final de todos, lo mismo que evalué para el resto de los nodos al último nodo, ya que la iteración para en el anteúltimo nodo. 

Por último, libero el vector y el hash con `free`. 

### hash_con_cada_clave

Si `hash_con_cada_clave` no recibe el hash o la función, no hace nada, devuelve `NULL`. 

Recorre la tabla de la misma que en `hash_destruir_todo` aplicando la función a cada par de la tabla, si el resultado de la función es `false` devuelve la cantidad de pares a los que fueron aplicadas las función. Si el resultado de la función es `true`, sigue recorriendo hasta terminar. Y devuelve la cantidad de pares en el hash. 

---

## Respuestas a las preguntas teóricas

### TDA - Diccionario

Un **diccionario** es un **tipo abstracto de dato (TDA)** que guarda pares **`<clave, valor>`**, es decir, a cada clave le asocio un valor, y que teniendo la clave me permite acceder al valor asociado. 

### Función de Hash y Caracterísiticas

Una **función de hash** convierte al conjunto de de claves de entrada en valores numérico usado para obtener las posiciones válidas en la tabla hash en donde se guardan los pares `<clave, valor>`. 

#### Características: 
- Aplicando la función hash a la misma clave siempre debe devolver el mismo valor, no puede haber componentes aleatorios. 
- Como la tabla de hash es finita, siempre existen colisiones, la función de hash debe distruir lo más uniformemente posible disminuyendo la cantidad de colisiones. 

### Tabla de Hash y Métodos para Resolución de Colisiones

La **tabla de hash** es una estructura que almacena valores y que permite la recuperación de los valores a través de claves. No pares en una tabla de hash que tenga clave iguales. 

Como las tablas de hash son finitas, puede haber más claves que espacios en la tabla de hash, es decir, que aplicando la función de hash a claves distintias me dan el mismo valor.

<div align="center">
<img width="70%" src="img/tabla_hash.jpg">
</div>

#### Rehash: 

Para asegurar de que la etapa de búsqueda sea O(1) debe haber pocas colisiones. El factor de carga: 
```
Factor de Carga = N/M 

N: Número de claves alamacenadas actualmente
M: Capacidad de la tabla de hash
```
El factor de carga indica el grado de ocupación de la tabla de hash y qué tan probable que haya colisiones. Cuando el factor de carga es mayor que 0,7 se debe rehashear aumentando la capcidad de la tabla de hash. 

- **Hash Abierto (Direccionamiento Cerrado)**: 
En caso de colisiones, los pares `<claves, valores>` en los cuales aplicando la función de hash a la clave dan el mismo valor se almacenan en una lista, es decir, que en caso de colisión, la insersión consiste en encontrar el valor correcto en la tabla de hash y agregar al final de la lista apuntada. 

<div align="center">
<img width="100%" src="img/hash_abierto.jpg">
</div>

- **Hash Cerrado (Direccionamiento Abierto)**:
Todos los pares `<clave, valor>` se guardan en la misma table de hash. En caso de colisión: 
    - **Probing Lineal**: Se recorre la tabla guardando el par en el próximo espacio libre que se encuentra. 
    - **Probing Cuadrático**: (intentos fallidos)<sup>2 para intentar insertar. 
    - **Hash Doble**: Aplicar una segunda función de hash cuando hay colisión. 

<div align="center">
<img width="100%" src="img/hash_cerrado.jpg">
</div>

- **Zona de Desborde**: Se mantiene una lista aparte para todas las colisiones. 
