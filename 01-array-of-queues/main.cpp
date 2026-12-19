
#include <iostream>
using namespace std;
struct nodo
{	int info;
	nodo *sig;
};
class Cola{	
    private:
		nodo *Ini;  
		nodo *Fin;
	public:
	    Cola();
        ~Cola();
        void ingresa(int n);
        void elimina();
        void mostrar_cola();
        int contarimpares(Cola arreglo[], int N);
        int sumamayores(Cola arreglo[], int N);
};

Cola::Cola()
{ Ini=Fin=NULL;
}

Cola::~Cola(){
    nodo *q;
    while(Ini){
        q=Ini;
        Ini=Ini->sig;
        delete q;
    }
}

void Cola::ingresa(int n)
{	nodo *q;
	q=new nodo;
	q->info=n;
	q->sig=NULL;
	if(!Ini)
	{	Ini=q;
		Fin=q;
	}
	else
	{	Fin->sig=q;
		Fin=q;
	}
}

void Cola::elimina()
{	nodo *q;
	if(Ini)
	{	q=Ini;
		Ini=Ini->sig;
		delete q;
	}
	if(!Ini)
		Fin=NULL;
}

void Cola::mostrar_cola()
{	Cola aux;
	while(Ini)
	{	cout<<"\t"<<Ini->info;
		aux.ingresa(Ini->info);
		elimina();
	}
	while(aux.Ini)
	{	ingresa(aux.Ini->info);
		aux.elimina();
	}
}

int Cola::contarimpares(Cola arreglo[], int N){ 
     int contador=0;
    for(int i=0; i<N; i++){
        Cola aux;
        while(arreglo[i].Ini){
            if(arreglo[i].Ini->info % 2 != 0)
                contador++;
            aux.ingresa(arreglo[i].Ini->info);
            arreglo[i].elimina();
        }
        while(aux.Ini){
            arreglo[i].ingresa(aux.Ini->info);
            aux.elimina();
        }
    }
    return contador;
}

int Cola::sumamayores(Cola arreglo[], int N){  
     int suma=0;
    for(int i=0; i<N; i++){
        Cola aux;
        int mayor=0;
        bool primero=true;
        while(arreglo[i].Ini){
            int valor=arreglo[i].Ini->info;
            if(primero || valor>mayor){
                mayor=valor;
                primero=false;
            }
            aux.ingresa(valor);
            arreglo[i].elimina();
        }
        while(aux.Ini){
            arreglo[i].ingresa(aux.Ini->info);
            aux.elimina();
        }
        suma+=mayor;
    }
    return suma;    
}

void llenar_arreglo(Cola arreglo[], int N)
{	int n;
	for(int i=0 ;i<N ;i++)
	{	cout<<"\n\t\tCola "<<i+1<<": Ingrese #, presione 0 para terminar.";
		do
		{	cout<<"\n\tIngrese un numero: ";
			cin>>n;
			if(n)
				arreglo[i].ingresa(n);
		}while(n);
	}
}

void mostrar_arreglo(Cola arreglo[], int N)
{	for(int i=0;i<N;i++)
	{	cout<<"\nCola "<<i+1<<": ";
		arreglo[i].mostrar_cola();
	}
}

int main()
{	int N;
	cout<<"¿Cuantas colas quiere en el arreglo? ";
	cin>>N;
 
	Cola *arreglo = new Cola[N];
 
	llenar_arreglo(arreglo,N);
 
	int opcion;
	do
	{	cout<<"menu:"<<endl;
		cout<<"1. mostrar arreglo de colas"<<endl;
		cout<<"2. Cantidad de numeros impares"<<endl;
		cout<<"3. suma de los elementos mayores de cada cola"<<endl;
		cout<<"4. Salir"<<endl;
		cout<<"Elija una opcion: "<<endl;
		cin>>opcion;
 
		if(opcion==1)
		{	cout<<"Arreglo de colas:"<<endl;
			mostrar_arreglo(arreglo,N);
		}
		else if(opcion==2)
		{	int impares = arreglo[0].contarimpares(arreglo,N);
			cout<<"Cantidad de numeros impares: "<<impares<<endl;
		}
		else if(opcion==3)
		{	int suma = arreglo[0].sumamayores(arreglo,N);
			cout<<"Suma de los elementos mayores de cada cola: "<<suma<<endl;
		}
		else if(opcion==4)
		{	cout<<"Saliendo..."<<endl;
		}
		else
		{	cout<<"Opcion invalida."<<endl;
		}
	}while(opcion!=4);
 
	delete [] arreglo;
 
	return 0;
}	
