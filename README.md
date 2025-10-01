
********************SIMULADOR DE CAJERO AUTOMÁTICO**********************
- Autor: Nelson Andres Acuña Cambronero
- Cédula: 116620490
- Fecha inicio: 09/Septiembre/2025
- Hora inicio: 22:34
- Fecha de finalización: 28/Septiembre/2025
- Hora de finalización: 17:48

Emula de manera similar a un cajero automático tradicional que podemos 
hallar en un banco o en nuestros diferentes lugares.


**************************DESCRIPCIÓN GENERAL***************************
La función principal de este programa es simular un cajero automático
para poder realizar depósitos de dinero, retirar dinero, consultar
el saldo de la cuenta y poder en caso necesario consultar el historial
de la cuenta.

*******************************INSTALACIÓN*******************************
Actualmente no requiere una instalación como tal, debido a que 
solamente con descargarlo y abrir el main.cpp se logra ejecutar

***********************USOS Y PINES DE INGRESO***************************
Dicho Emulador de Cajero Automático cuenta con 5 PINES válidos para 
realizar transacciones dentro de sus funciones los cuales son: 

PINES = {1412, 2612, 1996, 1998, 1204}.

Estos PINES dan la posibilidad de ingresar al menú y tener como saldo 
inicial un monto de ¢ 150,000.00, de los cuales podemos realizar retiros 
o bien depósitos a merced del usuario, esto debido a que no se 
pusieron límites de retiros o depósitos. Por otro lado el monto debe 
siempre ser mayor a ¢ 0.00.

Si se consulta el historial de transacciones si haber realizado trans-
acciones, este mostrará un mensaje dando a conocer al usuario que puede 
regresar al menú principal o bien "no", pero si seleccionan "no" estando
vacio el historial de transacciones, se finalizará la emulación del 
cajero automático.

Cuando el límite de transacciones llegue a 5, de igual manera se podra 
acceder a la consulta de saldo o bien al historial, pero si no desea 
regresar al menú principal, se cerrará el programa. Siempre mostrando
un mensaje de despedida.

Antes que nada quiero consientizar que tengo un conociemiento previo 
en el lenguaje de programación JAVA, por lo que implementé los hilos
(thread) y manipulación de tiempos de pausa (Chronos) para darle un 
toque personalizado al sistema de mi parte. Si bien debo aprender
mucho me gusta a veces retarme a realizar cosas un poco más complicadas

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