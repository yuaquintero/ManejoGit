/******************************************************************************

Gestion de catalogo de peliculas.
Se desea Organizar un catálogo de películas de una plataforma de streaming,
de manera que  se agilice la búsquedad de una película por su título.
El catálogo se almacenará en un árbol binario de búsqueda.
Cada película tiene el título, el género y año
La aplicación deberá permitir agregar una nueva película, buscar la película por
título, y mostrar el catálogo completo
*******************************************************************************/
#include <iostream>
#include <string>

using namespace std;


//representa el nodo de tipo
struct pelicula {
    string titulo;
    string genero;
    int anio;
    pelicula* izquierda;
    pelicula* derecha;
};
//crea una nodo de tipo de pelicula
pelicula* crearNodo(string titulo, string genero, int anio){
    pelicula* nueva= new pelicula();
    nueva->titulo=titulo;
    nueva->genero=genero;
    nueva->anio=anio;
    nueva->izquierda=nullptr;
    nueva->derecha=nullptr;

    return nueva;
}
//inserta un nuevo nodo en el arbol tomando la decision si es izquierda o derecha
pelicula* insertarPelicula(pelicula* raiz,string titulo, string genero, int anio)
{
    if(raiz==nullptr)
        return crearNodo(titulo,genero, anio);
    else{
        if(titulo<raiz->titulo)
            raiz->izquierda=insertarPelicula(raiz->izquierda,titulo,genero, anio);
        else
            raiz->derecha=insertarPelicula(raiz->derecha,titulo,genero, anio);

        return raiz;
    }

}
//buscar la pelicula por el titulo, realizando llamados recursivos de la función BuscarPelicula
pelicula* BuscarPelicula(pelicula* raiz, string titulo){

    if(raiz==nullptr || raiz->titulo==titulo)
        return raiz;
    if(titulo<raiz->titulo)
        return BuscarPelicula(raiz->izquierda, titulo);
    else
        return BuscarPelicula(raiz->derecha, titulo);
}

//recorrido inorden (recorrido del arbol)
void MostrarCatalogo(pelicula* raiz)
{
    if(raiz!=nullptr){
        MostrarCatalogo(raiz->izquierda);
        cout<<raiz->titulo<<" ("<<raiz->anio<<") - "<<raiz->genero<<endl;
        MostrarCatalogo(raiz->derecha);
    }
}


int main()
{
    pelicula * raiz=nullptr; //crearmos un nodo vacio
    int opcion=1;
    string titulo, genero;
    int anio;

    while(opcion!=0)
    {
        cout<<"************** CATALOGO DE PELICULAS ******************";
        cout<<"Seleccione una opcion"<<endl;
        cout<<"1. Insertar nueva pelicula"<<endl;
        cout<<"2. Buscar pelicula por titulo"<<endl;
        cout<<"3. Mostrar todo el catalogo"<<endl;
        cout<<"0. Salir"<<endl;
        cin>>opcion;

        switch(opcion)
        {

        case 1:
            cout<<"Ingrese el nombre de la pelicula:"<<endl;
            cin>>titulo;
            cout<<"Ingrese el genero: "<<endl;
            cin>>genero;
            cout<<"Ingrese el anio: "<<endl;
            cin>>anio;
            raiz=insertarPelicula(raiz, titulo, genero,anio);
            cout<<"pelicula insertada con exito"<<endl;
            break;

        case 2:
        {
            cout<<"Ingrese el nombre de la pelicula a buscar"<<endl;
            cin>>titulo;
            pelicula* peliculaEncontrada=BuscarPelicula(raiz, titulo);
            if(peliculaEncontrada)
                cout<<"Encontrada:  "<<peliculaEncontrada->titulo<<" ("<<peliculaEncontrada->anio<<") -"
                     <<peliculaEncontrada->genero<<endl;
            else
                cout<<"Titulo no encontrado"<<endl;
        }
        break;

        case 3:
        {
            cout<<"\nCatalogo completo: \n"<<endl;
            MostrarCatalogo(raiz);
            break;
        }
        default:
            if(opcion!=0)
                cout <<"Opcion no valida"<<endl;
            break;
        }
    }

    return 0;
}
