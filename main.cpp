/*
Autor: Nelson Andres Acuña Cambronero
Cédula: 116620490
Fecha inicio: 09/Septiembre/2025
Hora inicio: 22:34
Fecha de finalización: 28/Septiembre/2025
Hora de finalización: 17:48

*******************Simulador de cajero automático*********************
La función principal de este programa es simular un cajero automático
para poder realizar depositos de dinero, retirar dinero, consultar
el saldo de la cuenta y poder en caso necesario consultar el historial
de la cuenta.

Se va a tener posibilad a un máximo de 5 transacciones una vez que se
ingrese el PIN de la tarjeta y luego de esto solo se va a poder regresar
al menú para consultar el saldo de la cuenta, consultar el historial de
transacciones o bien salir del programa por la opción 5.


*************************Referencias**********************************
https://ss64.com/tools/locale.html
https://cplusplus.com/reference/clocale/setlocale/?kw=setLocale
https://en.cppreference.com/w/cpp/chrono/c/ctime
https://cplusplus.com/reference/sstream/stringstream/?kw=stringstream
https://cplusplus.com/reference/cstddef/size_t/
https://cplusplus.com/reference/string/string/insert/
https://en.cppreference.com/w/cpp/string/basic_string_view/npos
https://en.cppreference.com/w/cpp/thread/thread/thread.html
https://en.cppreference.com/w/cpp/header/chrono.html
*/

#include <iostream>
#include <locale.h>//Visualización de acentos en consola
#include <iomanip>//Parte de la librería de entrada/salida, utilizado para el setfill() y setw()
#include <conio.h>//Para mantener la clave en secreto, getch()
#include <vector>//Para trabajar con vectores
#include <ctime>//Para trabajar con la hora y fecha de los registros de transacciones
#include <sstream>//Para trabajar con el stringstream
#include <thread>//Para detener el ciclo del código durante una 'x' cantidad de segundos
#include <chrono>//Para efectuar los segundos al thread

using namespace std;

//Estructuras
struct transacciones
{
    string hora;//Hora militar, en el siguiente formato hh:mm:ss
    string fecha;//Fecha día/mes/año
    string tipo_operacion;//tipo de operación realizada {Consulta, Retiro, Depósito}
    double monto;//Monto involucrado en la operación realizada
    double saldo;//Saldo disponible luego de la operación

};

bool valida_pin(const vector<int>, int &);
void ocultar_pin(int &);
void menu_principal(int &);
void valida_monto(double &);
bool regresar_menu(bool&);
string formato_contable(double &);
void retirar_dinero(vector<transacciones> &, string &, string &, string &, double &, double &, bool &);
void depositar_dinero(vector<transacciones> &, string &, string &, string &, double &, double &, bool &);
void historial_transacciones(vector<transacciones> &);
void fecha_hora(string &, string &);
void nueva_transaccion(vector<transacciones> &, string &, string &, string &, double &, double & );

int main()
{
    //Constantes
    const vector<int> pines = {1412, 2612, 1996, 1998, 1204};

    //Variables
    vector<transacciones> trans_realizadas;//Va a contener la cantidad de transacciones que el cliente vaya realizando
    transacciones trans_cliente;//La estructura antes definida para formar los datos de cada transacción
    int clave = 0;//Clave o PIN de la tarjeta
    int opc_usuario = 0;//Opción proporcionada por el usuario
    string fecha = "";//Fecha de la transacción
    string hora = "";//Hora de la transacción
    string tipo_operacion = "";//El tipo de operación que se realiza
    double monto = 0.0;//Monto involucrado en la transacción
    double saldo_cuenta = 150000.0;//Saldo de la cuenta inicial y posteriormente se convierte en el saldo disponible
    bool alcanza_limite = false;//En caso de que se alcance el límite de operaciones para cerrar el programa
    bool salir_programa = false;//Cuando se haya excedido el límite de transacciones y este sea true, el programa se cerrará

    //Para visualización de acentos en consola
    setlocale(LC_ALL, "es-CR");

    /*Solicitamos al usuario y validamos el pin
    para poder ingresar al menú del cajero automático
    */
    if(!valida_pin(pines, clave))
    {
        return 0;
    }

    /*
    Este do/while repite el menú principal y las funciones del
    cajero automático hasta que el usuario digite 5.
    */
    do
    {
        /*
        Aquí capturamos algún error del usuario a la hora de ingresar un valor
        diferente al esperado.
        */
        try
        {
            //Imprimimos y validamos el menú de opciones
            menu_principal(opc_usuario);
            /*
            Si la opción ingresada por el usuario es diferente al tipo de valor
            esperado (int), el cin entra en fallo (cin.fail()) por lo que se
            procede a limpiar el fail (cin.clear()) y luego a ignorar algún
            búfer restante (cin.ignore()).
            */
            if(cin.fail())
            {
                cin.clear();//Limpia el fallo del cin
                cin.ignore(100, '\n');//ignora alguna búfer restante hasta el ENTER
                //Lanzamos el mensaje de error para este caso
                throw runtime_error("Entrada inválida: solo se permiten valores de 1-5");
            }
        }
        //Capturamos la excepción del error
        catch(const exception& e)
        {
            //Imprimimos el Error para que el usuario sepa cual es.
            cerr << "Error: " << e.what() << endl;

        }

        /*
        Se valora el caso según la opción elegida por el usuario
        */
        switch(opc_usuario)
        {
        case 1: //Consultar saldo

            do
            {
                system("CLS");//Limpia o borra pantalla
                //Se imprime el mensaje de despedida
                cout << setfill('=') << setw(44) << "=" << endl;
                cout << left << setfill(' ') << setw(44) << "              CONSULTAR SALDO" << endl;//15 caracteres (CONSULTAR SALDO)
                cout << setfill('=') << setw(44) << "=" << endl;

                cout << left << "\nSu saldo actual es: " << formato_contable(saldo_cuenta) << endl;
            }
            while(regresar_menu(salir_programa));
            break;

        case 2: //Retirar dinero
            system("CLS");//Limpia o borra pantalla

            //do/while que se repite mientra que el usuario no regrese al menú principal
            do
            {
                //Limita las transacciones del cliente, máximo (5), se coloca 4 por motivo de que del 0 al 4 hay 5 números; por tal razón es 4 {}
                if(trans_realizadas.size() <= 4)
                {
                    //Función que retira el dinero de la cuenta
                    retirar_dinero(trans_realizadas, fecha, hora, tipo_operacion, monto, saldo_cuenta, alcanza_limite);
                }
                else
                {
                    system("CLS");//Limpia o borra pantalla
                    cout << "Has alcanzado el límite de transacciones permitidas (5). \n\nRegresando al menú principal..." << endl;
                    this_thread::sleep_for(chrono::seconds(1));//Mantenemos el mensaje por 1 segundo.
                    alcanza_limite = true; //Se pasa que ya alcanzó el limite de operaciones
                    system("CLS");//Limpia o borra pantalla
                }
            }
            while(regresar_menu(salir_programa) && alcanza_limite != true);//Repitase si el usuario no desea regresar al menú principal

            /*Cerramos el sistema por motivos de que el usuario no desea regresar
            al menú principal y ya alcanzo el límite máximo de transacciones
            */
            if(salir_programa == true && alcanza_limite == true)
            {
                system("CLS");//Limpia o borra pantalla
                cout << "Gracias por utilizar el simulador de Cajero Automático. \n\nRegrese pronto...\n" << endl;
                this_thread::sleep_for(chrono::seconds(2));//Damos tiempo de 2 segundos para mostrar el mensaje
                //Cerramos el programa
                return 0;
            }
            break;

        case 3: //Depositar dinero
            system("CLS");//Limpia o borra pantalla
            //do/while que se repite mientra que el usuario no regrese al menú principal
            do
            {
                //Limita las transacciones del cliente, máximo (5), se coloca 4 por motivo de que del 0 al 4 hay 5 números; por tal razón es 4 {}
                if(trans_realizadas.size() <= 4)
                {
                    //Función que deposita el dinero a la cuenta
                    depositar_dinero(trans_realizadas, fecha, hora, tipo_operacion, monto, saldo_cuenta, alcanza_limite);
                }
                else
                {
                    system("CLS");//Limpia o borra pantalla
                    cout << "Has alcanzado el límite de transacciones permitidas (5). \n\nRegresando al menú principal..." << endl;
                    this_thread::sleep_for(chrono::seconds(1));//Mantenemos el mensaje por 1 segundo.
                    alcanza_limite = true; //Se pasa que ya alcanzó el limite de operaciones
                    system("CLS");//Limpia o borra pantalla

                }
            }
            while(regresar_menu(salir_programa) && alcanza_limite != true);//Repitase si el usuario no desea regresar al menú principal

            /*Cerramos el sistema por motivos de que el usuario no desea regresar
            al menú principal y ya alcanzo el límite máximo de transacciones
            */
            if(salir_programa == true && alcanza_limite == true)
            {
                system("CLS");//Limpia o borra pantalla
                cout << "Gracias por utilizar el simulador de Cajero Automático. \n\nRegrese pronto...\n" << endl;
                this_thread::sleep_for(chrono::seconds(2));//Damos tiempo de 2 segundos para mostrar el mensaje
                //Cerramos el programa
                return 0;
            }
            break;

        case 4: //Ver historial de transacciones
            system("CLS");//Limpia o borra pantalla
            do
            {

                /*
                Cerramos el sistema por motivos de que el usuario no desea regresar
                al menú principal
                */
                if(salir_programa == true && trans_realizadas.size() == 0)
                {
                    system("CLS");//Limpia o borra pantalla
                    cout << "Gracias por utilizar el simulador de Cajero Automático. \n\nRegrese pronto...\n" << endl;
                    this_thread::sleep_for(chrono::seconds(2));//Damos tiempo de 2 segundos para mostrar el mensaje
                    //Cerramos el programa
                    return 0;
                }

                //Función que muestra las transacciones realizadas por el usuario
                historial_transacciones(trans_realizadas);
            }
            while(regresar_menu(salir_programa));//Repitase si el usuario no desea regresar al menú principal
            break;

        case 5: //Salir
            //Se imprime el mensaje de despedida
            cout << setfill('=') << setw(44) << "=" << endl;
            cout << left << setfill(' ') << setw(44) << "         GRACIAS POR USAR EL CAJERO" << endl;//26 caracteres (GRACIAS POR USAR EL CAJERO)
            cout << setfill('=') << setw(44) << "=" << endl;

            cout << left << setfill(' ') << setw(44) << "\n¡Hata pronto!" << endl;
            break;

        default: //Opción inválida
            cout << "Opción inválida, vuelva a intentarlo." << endl;
            this_thread::sleep_for(chrono::seconds(1));//Paramos el sistema por 2 segundos para mostrar el mensaje de despedida
            system("CLS");//Limpia o borra pantalla
            break;
        }

    }
    while(opc_usuario != 5);


    return 0;
}

/*Nos ayuda a que cuando el usuario ingrese el pin,
esta se muestre en asteriscos (*), de esta manera
es segura a ojos no deseados.
Además permite que solo se digite números y no más de 4 dígitos;
en caso de que se digite alguna letra o se exeda a más de 4
dígitos se reproduzca un beep.

*/
void ocultar_pin(int &pin_int)
{
    string pin = "";
    char caracter{' '};

    do
    {

        cout << setfill('=') << setw(44) << "=" << endl;
        cout << setfill(' ') << setw(44) << "BIENVENIDO AL SIMULADOR DE CAJERO AUTOMÁTICO" << endl;
        cout << setfill('=') << setw(44) << "=" << endl;
        cout << left << setfill(' ') << "\nPor favor, ingrese su PIN (4 dígitos): ";

        //Repetimos mientras la tecla presionada sea diferente de ENTER
        while((caracter = _getch()) != '\r') // '\r' = Enter
        {
            //Si la tecla presionada es el Backspace entonces
            if(caracter == '\b') // '\b' = Backspace
            {
                //Si el pin no está vacío entonces
                if(!pin.empty())
                {
                    //Usamos pop_back() para borrar el último caracter ingresado en el string, siempre que el strin no esté vacio
                    pin.pop_back();
                    // Borra el asterisco de la tecla presionada por el usuario
                    cout << "\b \b";// \b = mueve el cursor un espacio atrás, " " = reemplaza el asterisco por espacio en blanco
                }
            }
            // Sino, valide que no haya más de 4 dígitos en el PIN y que sean dígitos no letras
            else if(isdigit(caracter) && pin.length() < 4)
            {
                //Se agrega lo digitado al string pin
                pin += caracter;
                //se imprime un '*' en lugar de un espacio en blanco
                cout << '*';
            }
            else // En caso que en el pin o la clave se desee digitar una letra, reproduce un beep
            {
                cout << "\a"; //En caso que se digite una letra o tecla diferente a número, reproduce un beep
                if(!isdigit(caracter))
                {
                    cout << "PIN inválido: No se admiten letras"; //En caso que se digite una letra o tecla diferente a número, reproduce un beep
                    this_thread::sleep_for(chrono::seconds(1));//Detenemos el programa por 1 segundos para que el usuario lea el error.
                    cout << setfill('\b') << setw(34) << "\b";//Retrocedemos los 34 caracteres del mensaje ("PIN inválido: No se admiten letras")
                    cout << setfill(' ') << setw(34) << " ";//Reemplazamos por espacios en blanco
                    cout << setfill('\b') << setw(34) << "\b";//Volvemos a retroceder para lograr insertar el PIN nuevamente
                }
            }
        }

        //Muestra que debe tener mínimo máximo 4 dígitos el PIN
        if(pin.length() != 4)
        {
            cout << "\n\nPIN inválido: debe contener exactamente 4 dígitos.\n" << endl;
            this_thread::sleep_for(chrono::seconds(1));//Paramos el sistema por 2 segundos para mostrar el mensaje de despedida
            system("CLS");//Limpia o borra pantalla

        }
    }
    while(pin.length() != 4);//Este do/while verifica que no haya espacios en blancos ni menos de 4 dígitos en el pin

    //Realizamos la conversión de dato tipo string a tipo int, para validar
    pin_int = atoi(pin.c_str());
    system("CLS");//Limpia o borra pantalla
}

/*
Esta función valida que el pin digitado por el usuario coincida
con el pin de la tarjeta, de no coincidir, retornará false.

Se tiene en cuenta 5 PINES de manera que el usuario puede ingresar
cualquiera que guste y luego iniciará a gestionarse dentro de las
opciones del menú principal
*/
bool valida_pin(const vector<int> pines_guardados, int &pin_usuario)
{
    //Cantidad de oportunidades para el usuario intentar la contraseña = 3 intentos
    for(int i = 0; i < 3 ; i++)
    {
        //Se solicita el pin al usuario
        ocultar_pin(pin_usuario);

        /*Se compara cada registro de pines o claves del vector con la
        ingresada por el usuario, recorre todo el registro de pines dentro
        del vector pines_guardados*/
        for(int pin_vector : pines_guardados)
        {
            //Si el pin que el usuario insertó es igual a alguno del vector, retorna true, finaliza función
            if(pin_vector == pin_usuario)
            {
                //En caso de que sí se encuentre un pin dentro del vector igual al digitado por el usuario
                return true;
            }
        }

        cout << "\nPIN inválido, intente de nuevo (Quedan " << (3-(i+1)) << " intentos)" << endl;
        this_thread::sleep_for(chrono::seconds(2));//Paramos el sistema por 2 segundos para mostrar el mensaje de despedida
        system("CLS");//Limpia o borra pantalla
    }

    cout << "\nSe agotaron los intentos. Cerrando el programa" << endl;

    /*Se agotan los intentos por tanto se retorna false y salimos de la
    función*/
    return false;
}

/*
Nos muestra el menú cada vez que sea necesario
*/
void menu_principal(int &opc_usuario)
{
    cout << setfill('=') << setw(44) << "=" << endl;
    cout << left << setfill(' ') << setw(44) << "              MENÚ DE OPCIONES" << endl;//16 caracteres (MENÚ DE OPCIONES)
    cout << setfill('=') << setw(44) << "=" << endl;

    cout << left << setfill(' ') << setw(44) << "\n1. Consultar saldo" << endl;
    cout << left << setfill(' ') << setw(44) << "2. Retirar dinero" << endl;
    cout << left << setfill(' ') << setw(44) << "3. Depositar dinero" << endl;
    cout << left << setfill(' ') << setw(44) << "4. Ver historial de transacciones" << endl;
    cout << left << setfill(' ') << setw(44) << "5. Salir" << endl;

    cout << left << "\nSeleccione una opción: ";
    cin >> opc_usuario;

    system("CLS");//Limpia o borra pantalla

}

/*
Valida si el usuario desea regresar al menú principal
*/
bool regresar_menu(bool& salir_programa)
{
    int opc_usuario;

    do
    {
        /*
            Aquí capturamos algún error del usuario a la hora de ingresar un valor
            diferente al esperado.
            */
        cout << "\n¿Desea volver al menú principal? Digite 1 para sí o 0 para No" << endl;
        cout << "R/: ";
        try
        {
            cin >> opc_usuario;
            /*
            Si la opción ingresada por el usuario es diferente al tipo de valor
            esperado (int), el cin entra en fallo (cin.fail()) por lo que se
            procede a limpiar el fail (cin.clear()) y luego a ignorar algún
            búfer restante (cin.ignore()).
            */
            if(cin.fail() || (opc_usuario != 1 && opc_usuario != 0))
            {
                cin.clear();//Limpia el fallo del cin
                cin.ignore(100, '\n');//ignora alguna búfer restante hasta el ENTER
                //Lanzamos el mensaje de error para este caso
                throw runtime_error("Entrada inválida: Digite 1 para SÍ o 0 para NO");
            }

            switch(opc_usuario)
            {
            case 0:
                system("CLS");//Limpia o borra pantalla
                salir_programa = true;
                //No regresamos al menú de opciones
                return true;
                break;
            case 1:
                system("CLS");//Limpia o borra pantalla
                salir_programa = false;
                //Regresamos al menú de opciones
                return false;
                break;
            default:
                throw runtime_error("Entrada inválida: Digite 1 para SÍ o 0 para NO");
                break;
            }

        }
        //Capturamos la excepción del error
        catch(const exception& e)
        {
            //Imprimimos el Error para que el usuario sepa cual es.
            cerr << "\nError: " << e.what() << endl;
            system("PAUSE");//Pausa la pantalla hasta presionar una tecla
            system("CLS");//Limpia o borra pantalla
        }

    }
    while(true);
}

/*
Brinda el formato contable necesario para visualizar
los montos dentro de la pantalla del cajero automático
*/
string formato_contable(double &monto)
{
    //creamos un objeto stringstream
    stringstream str_stream;
    //Al objeto creado pasamos el monto con 2 decimales
    str_stream << fixed << setprecision(2) << monto;
    //Convertimos el objeto stringstream a tipo string
    string str_monto = str_stream.str();

    //Establecemos un objeto de tipo Size_t
    size_t punto = str_monto.find('.');
    //Añadimos la parte entera al antes_punto
    string antes_punto = str_monto.substr(0, punto);
    //Añadimos los decimales a decimales
    string decimales = str_monto.substr(punto);

    //Establecemos un dato de tipo string que recibirá el monto con comas
    string format_contable;
    //Otro de tipo int que contará cada 3 caracteres para agregar la coma ','
    int contador = 0;
    //Recorremos la cantidad de posiciones del monto para agregar las comas
    for(int i = antes_punto.size() - 1; i >= 0; i-- )
    {
        /*
        insert(Posción, Cantidad de caracteres a insertar, Caracter a insertar)
        */
        format_contable.insert(0,1,antes_punto[i]);
        contador++;//Sumamos al contador +1
        /*
        El residuo de contador / 3 es 0 y
        el valor de i es diferente de 0, osea que
        aún hay números dentro del monto.
        */
        if(contador % 3 == 0 && i != 0)
        {
            //Se inserta una coma, separador de miles
            format_contable.insert(0,1,',');
        }
    }

    return "¢ " + format_contable + decimales;
}

/*
Esta función retira dinero de la cuenta.
Evita montos mayores al saldo de la cuenta y
muestra el saldo restante
*/
void retirar_dinero(vector<transacciones> &trans_realizadas, string &fecha, string &hora,
                    string &tipo_trans, double &monto_retiro, double &saldo_cuenta, bool &alcanza_limite)
{
    tipo_trans = "Retiro";
    //variable que nos ayuda a repetir o detener el bucle
    bool repetir;

    //do/while que repite mientras haya un error en el monto a retirar
    do
    {
        system("CLS");//Limpia o borra pantalla
        repetir = false;
        //Imprimimos el encabezado
        cout << setfill('=') << setw(44) << "=" << endl;
        cout << left << setfill(' ') << setw(44) << "               RETIRAR DINERO" << endl;//14 caracteres (RETIRAR DINERO)
        cout << setfill('=') << setw(44) << "=" << endl;
        //Solicitamos el monto a retirar por el usuario
        cout << left << "\nIngrese el monto a retirar: ¢ ";
        //Capturamos algún posible error del usuario al ingresar el monto de retiro
        try
        {
            //Se toma el monto de retiro
            valida_monto(monto_retiro);
            cout << "\n\nProcesando transacción..." << endl;
            this_thread::sleep_for(chrono::seconds(1));//Paramos el sistema por 1 segundos para mostrar el mensaje de despedida
            //En caso de que cin falle o lo digitado sea diferente a un número
            if(cin.fail())
            {
                cin.clear();//Limpia el fallo del cin
                cin.ignore(100, '\n');//ignora alguna búfer restante hasta el ENTER
                //Lanzamos el error en tiempo de ejecución: "Entrada inválida: no se admiten letras"
                throw runtime_error("Entrada inválida: no se admiten letras");

            }
            else if(monto_retiro <= 0.0)//Validamos que el monto ingresado sea mayor a cero '0'
            {
                //Lanzamos el error por monto menor o igual a cero (¢0.00)
                throw runtime_error("El monto debe ser mayor a cero (¢0.00)");
            }
        }
        catch(const exception &e)//Capturamos la excepción dentro del catch
        {
            //repetimos el bucle = true
            repetir = true;
            //Lanzamos el mensaje: "Error: " + el mensaje del error.
            cerr << "\nError: " << e.what() << endl;
            system("PAUSE");//Pausa la pantalla hasta presionar una tecla
            system("CLS");//Limpia o borra pantalla
            continue;
        }

    }//Fin del do/while
    while(repetir == true);//Repitase mientra repetir sea true

    if(monto_retiro > saldo_cuenta)
    {

        //Lanzamos el error en tiempo de ejecución: "Fondos insuficientes. Su saldo es: ¢ " + el saldo de la cuenta actual.
        cout << "\nFondos insuficientes. Su saldo es: " + formato_contable(saldo_cuenta) << endl;

    }
    else if(monto_retiro <= saldo_cuenta)
    {

        cout << "\nRetiro exitoso." << endl;
        //Restamos el monto de retiro al saldo de la cuenta.
        saldo_cuenta = saldo_cuenta - monto_retiro;
        //Imprimimos el saldo restante
        cout << "\nSaldo restante: " + formato_contable(saldo_cuenta) << endl;
        //Tomamos la fecha y hora
        fecha_hora(fecha, hora);
        //Llenamos la información del historial de transacciones
        nueva_transaccion(trans_realizadas, fecha, hora, tipo_trans, monto_retiro, saldo_cuenta);

    }

}

/*
Esta función permite al usuario depositar dinero, de manera
que pueda aumentar su saldo disponible para hacer retiros
*/
void depositar_dinero(vector<transacciones> &trans_realizadas, string & fecha, string & hora,
                      string & tipo_trans, double &monto_deposito, double &saldo_cuenta, bool &alcanza_limite)
{
    tipo_trans = "Depósito";//Tipo de transacción
    bool repetir;//Variable que permite repetir el bucle cuando hay un error en el monto por caracteres no admitidos como letras o signos

    //Repitase hasta que se ingrese un monto válido
    do
    {
        system("CLS");//Limpia o borra pantalla
        repetir = false;//Inicializamos en false;
        //Imprimimos el encabezado
        cout << setfill('=') << setw(44) << "=" << endl;
        cout << left << setfill(' ') << setw(44) << "              DEPOSITAR DINERO" << endl;//16 caracteres (DEPOSITAR DINERO)
        cout << setfill('=') << setw(44) << "=" << endl;
        //Solicitamos el monto a retirar por el usuario
        cout << left << "\nIngrese monto a depositar: ¢ ";
        //Capturamos algún posible error del usuario al ingresar el monto de deposito
        try
        {
            //Se toma el monto de deposito
            valida_monto(monto_deposito);
            cout << "\n\nProcesando transacción..." << endl;
            this_thread::sleep_for(chrono::seconds(1));//Paramos el sistema por 1 segundos para mostrar el mensaje de despedida
            //En caso de que cin falle o lo digitado sea diferente a un número
            if(cin.fail())
            {
                cin.clear();//Limpia el fallo del cin
                cin.ignore(100, '\n');//ignora alguna búfer restante hasta el ENTER
                //Lanzamos el error en tiempo de ejecución: "Entrada inválida: no se admiten letras"
                throw runtime_error("Entrada inválida: no se admiten letras");
            }
            else if(monto_deposito <= 0.0)//Validamos que el monto ingresado sea mayor a cero '0'
            {
                //Lanzamos el error por monto menor o igual a cero (¢0.00)
                throw runtime_error("El monto debe ser mayor a cero (¢0.00)");
            }
        }
        catch(const exception &e)
        {
            //repetimos el bucle = true
            repetir = true;
            //Lanzamos el mensaje: "Error: " + el mensaje del error.
            cerr << "Error: " << e.what() << endl;
            system("PAUSE");//Pausa la pantalla hasta presionar una tecla
            system("CLS");//Limpia o borra pantalla
            continue;
        }

        cout << "\n\nDepósito exitoso." << endl;
        //Sumamos el deposito al saldo de la cuenta
        saldo_cuenta = saldo_cuenta + monto_deposito;
        cout << "\n\nSaldo actual: " + formato_contable(saldo_cuenta) << endl;
        //Tomamos la fecha y hora
        fecha_hora(fecha, hora);
        //Llenamos la información del historial de transacciones
        nueva_transaccion(trans_realizadas, fecha, hora, tipo_trans, monto_deposito, saldo_cuenta);

    }
    while(repetir == true);



}

/*
En este caso, se valida el monto. No debe estar vacío, ni llevar más de una coma ',' o punto '.' para efectos contables
*/
void valida_monto(double & doub_monto)
{
    string monto_usuario = "";
    char caracter{' '};

    //do/while que verifica que no se admitan montos en blanco
    do
    {

        //Repetimos mientras la tecla presionada sea diferente de ENTER
        while((caracter = _getch()) != '\r') // '\r' = Enter
        {
            //Si la tecla presionada es el Backspace entonces
            if(caracter == '\b') // '\b' = Backspace
            {
                //Si el monto_usuario no está vacío entonces
                if(!monto_usuario.empty())
                {
                    //Usamos pop_back() para borrar el último caracter ingresado en el string, siempre que el strin no esté vacio
                    monto_usuario.pop_back();
                    // Borra el asterisco de la tecla presionada por el usuario
                    cout << "\b \b";// \b = mueve el cursor un espacio atrás, " " = reemplaza el asterisco por espacio en blanco
                }
            }
            /* Sino, valida que sean dígitos no letras y
            que además se admitan 1 solo '.' por si se necesita insertar decimales.
            No admite más de un punto '.' además lo transforma en coma para que el
            double lo lea como decimal*/
            else if(isdigit(caracter) || ((caracter == ',' || caracter == '.') && monto_usuario.find(',') == string::npos))//Basicamente mientras no se encuentre un punto '.', permitase agregarlo.
            {
                //Si el caracter es '.' y el monto esta vacío, notificamos al usuario mediante beep
                if((caracter == ',' || caracter == '.') && monto_usuario.empty())
                {
                    //Reproducimos sonido
                    cout << "\a";
                    //Saltamos el resto y volvemos al inicio del bucle
                    continue;
                }
                //El stod() no reconoce '.' como separador de decimales, por lo que hay que reemplazar los '.' por ',' para que pueda restarse decimales al saldo principal
                if(caracter == '.')
                {
                    //convertimos de '.' a ','
                    caracter = ',';
                }
                //Se agrega lo digitado al string monto_usuario
                monto_usuario += caracter;
                //se muestra la tecla presionada
                cout << caracter;
            }

            else // En caso que en el monto_usuario que se desee digitar sean letras, reproduce un beep
            {
                cout << "\a"; //En caso que se digite una letra o tecla diferente a número, reproduce un beep
                if(!isdigit(caracter))
                {
                    cout << "Monto inválido: No se admiten letras"; //En caso que se digite una letra o tecla diferente a número, reproduce un beep
                    this_thread::sleep_for(chrono::seconds(1));//Detenemos el programa por 3 segundos para que el usuario lea el error.
                    cout << setfill('\b') << setw(36) << "\b";//Retrocedemos los 36 caracteres del mensaje ("Monto inválido: No se admiten letras")
                    cout << setfill(' ') << setw(36) << " ";//Reemplazamos por espacios en blanco
                    cout << setfill('\b') << setw(36) << "\b";//Volvemos a retroceder para lograr insertar el PIN nuevamente
                }
                //Saltamos el resto y volvemos al inicio del bucle
                continue;

            }
        }
    }
    while(monto_usuario.length() == 0);//Este do/while verifica que no se introduzca montos en blanco
    //convertimos el monto de tipo string a double que es el dato necesario
    doub_monto = stod(monto_usuario);
}

/*
Nos muestra el registro de las transacciones realizadas en el cajero automático
*/
void historial_transacciones(vector<transacciones>& hist_transacciones)
{
    if(hist_transacciones.size() != 0)
    {
        //Imprimimos el título
        cout << setfill('=') << setw(62) << "=" << endl;
        cout << left << setfill(' ') << setw(62) << "                  HISTORIAL DE TRANSACCIONES" << endl;//26 caracteres (HISTORIAL DE TRANSACCIONES)
        cout << setfill('=') << setw(62) << "=" << endl;


        //Imprimimos los encabezados
        cout << left << setfill(' ') << "|" << setw(10) << "  Fecha" <<
             "|" << setw(10) << "   Hora" <<
             "|" << setw(8) << "  Tipo" <<
             "|" << setw(14) << "    Monto" <<
             "|" << setw(14) << "Saldo después" << "|" << endl;
        //Linea inferior
        cout << left << setfill('-') << setw(62) << "-" << endl;

        for(auto & transaccion:hist_transacciones)
        {


            //Imprimimos las transacciones realizadas
            cout << left << setfill(' ') << "|" << setw(10) << transaccion.fecha <<
                 "|" <<  setw(10) << transaccion.hora <<
                 "|" << setw(8) << transaccion.tipo_operacion <<
                 "|" << setw(14) << formato_contable(transaccion.monto) <<
                 "|" << setw(14) << formato_contable(transaccion.saldo) << "|" << endl;
        }
    }
    else
    {
        cout << "No existen transcciones registradas" << endl;
        this_thread::sleep_for(chrono::seconds(1));//Paramos el sistema por 2 segundos para mostrar el mensaje de despedida
        system("CLS");//Limpia o borra pantalla
    }
}

/*
Nos provee la fecha y hora para los registros de las transacciones
*/
void fecha_hora(string& fecha, string& hora)
{
    //Obtiene el tiempo actual en segundos
    time_t hora_actual = time(0);
    // Convierte el tiempo actual a una estructura tm con la hora local
    tm* tiempo = localtime(&hora_actual);//"tm" significa time

    //Arreglos de caracteres para almacenar la fecha y hora formateadas
    char char_fecha[9];
    char char_hora[9];

    //Formatea la fecha usando la estructura de tiempo local
    strftime(char_fecha, size(char_fecha), "%d/%m/%y", tiempo);//Formateamos la fecha strftime(buffer[x], maxSiza, format, timeStruct)
    // Formatea la hora usando la estructura de tiempo local
    strftime(char_hora, size(char_hora), "%H:%M:%S", tiempo);

    //Asigna los valores formateados a las variables de salida
    fecha = char_fecha;
    hora = char_hora;
}

/*
Esta función nos establece cada transacción realizada en el cajero,
la añade a la estructura transacciones y luego al vector.
*/
void nueva_transaccion(vector<transacciones> &vect_transacciones, string &fecha, string &hora,
                       string &tipo_trans, double &monto_trans, double &saldo_despues)
{
    //Nuevo objeto de struct transacciones
    transacciones trans_usuario;
    //Agregamos los valores a la estructura de datos
    trans_usuario.fecha = fecha;
    trans_usuario.hora = hora;
    trans_usuario.tipo_operacion = tipo_trans;
    trans_usuario.monto = monto_trans;
    trans_usuario.saldo = saldo_despues;
    //Insertamos los datos en el vector de transacciones
    vect_transacciones.push_back(trans_usuario);
}
