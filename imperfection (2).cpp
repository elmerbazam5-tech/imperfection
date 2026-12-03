// IM(PERFECTION) - Simulador de vida escolar de 5 anos (prototipo en C++)
// Compilar:  g++ imperfection.cpp -o imperfection
// Ejecutar:  ./imperfection   (en Windows: imperfection.exe)

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ANIOS = 5;
const int SEMANAS = 4;

// ===== ESTRUCTURAS =====
struct Personaje {
    string nombre, cabello, piel, comida, musica;
    int notas = 60, disciplina = 30, social = 30, reputacion = 50, profesores = 30, energia = 80;
};

struct Npc {                       // personaje con "memoria"
    string nombre;
    int relacion;
    vector<string> recuerdos;
    Npc(const string& n = "") : nombre(n), relacion(0) {}   // constructor (compatible con C++11)
    bool recuerda(const string& r) const {
        return find(recuerdos.begin(), recuerdos.end(), r) != recuerdos.end();
    }
};

// ===== ESTADO GLOBAL DEL JUEGO =====
Personaje jugador;
vector<Npc> npcs = { {"Sofia"}, {"Dario"}, {"Leo"}, {"Camila"} };
int anio = 1, semana = 1;
int ausencias = 0, conflictos = 0;
int director = 0;                  // 0 = no lo ha visto, 1 = lo ayudo, -1 = lo ignoro
vector<int> historial;             // promedio de cada ano

// ===== FUNCIONES AUXILIARES =====
int limitar(int v) { return max(0, min(100, v)); }

void cambiar(int& stat, int delta) { stat = limitar(stat + delta); }

Npc& npc(const string& n) {
    for (auto& x : npcs) if (x.nombre == n) return x;
    return npcs[0];
}

int pedir(int maximo) {            // pide un numero entre 1 y maximo
    int op = 0;
    while (true) {
        cout << "> ";
        if (!(cin >> op)) { cin.clear(); cin.ignore(1000, '\n'); }
        else if (op >= 1 && op <= maximo) { cin.ignore(1000, '\n'); return op; }
        cout << "Opcion invalida.\n";
    }
}

void pausa() { cout << "\n[Enter para continuar]"; cin.get(); }

void linea() { cout << "\n------------------------------------------\n"; }

void mostrarEstado() {
    cout << "\n[" << jugador.nombre << "] Notas:" << jugador.notas << "  Energia:" << jugador.energia
         << "  Disciplina:" << jugador.disciplina << "  Social:" << jugador.social
         << "  Reputacion:" << jugador.reputacion << "\n";
}

// ===== PROLOGO =====
void prologo() {
    cout << "\n\n        I M ( P E R F E C T I O N )\n\n";
    cout << "  Un nuevo ciclo escolar.\n  Una escuela mas lejos de casa.\n  Cinco anos por delante.\n\n";
    cout << "  La perfeccion no es el objetivo.\n  La experiencia es la historia.\n";
    pausa();
}

// ===== CREACION DE PERSONAJE =====
string elegir(const string& titulo, const vector<string>& opciones) {
    cout << "\n" << titulo << ":\n";
    for (size_t i = 0; i < opciones.size(); i++) cout << "  " << i + 1 << ") " << opciones[i] << "\n";
    return opciones[pedir(opciones.size()) - 1];
}

void crearPersonaje() {
    cout << "\n=== CREA A TU ESTUDIANTE ===\nNombre: ";
    getline(cin, jugador.nombre);
    if (jugador.nombre.empty()) jugador.nombre = "Alex";
    jugador.cabello = elegir("Cabello", {"Castano", "Negro", "Rubio", "Pelirrojo"});
    jugador.piel    = elegir("Tono de piel", {"Claro", "Medio", "Moreno", "Oscuro"});
    jugador.comida  = elegir("Comida favorita", {"Pizza", "Hamburguesa", "Tacos", "Pasta"});
    jugador.musica  = elegir("Musica favorita", {"Pop", "Rock", "Hip-hop", "Indie"});
    cout << "\nPais: Estados Unidos | Colegio: Nea Archi (publico)\n";
    pausa();
}

// ===== FASE 1: 5 DIAS DE EXPLORACION (3 momentos por dia) =====
void encuentroDirector() {
    linea();
    cout << "Frente al colegio, un senor de corbata pelea con su bicicleta:\nla cadena se salio. Es el director.\n";
    cout << "  1) Ayudarlo a arreglarla\n  2) Seguir de largo\n";
    if (pedir(2) == 1) {
        director = 1;
        cambiar(jugador.profesores, 12); cambiar(jugador.notas, 5);
        cout << "El director sonrie: \"Gracias, joven. Lo recordare.\" (+ ventaja academica)\n";
    } else {
        director = -1;
        cout << "Sigues caminando. Tal vez ni era importante...\n";
    }
}

void exploracion() {
    const string momentos[3] = {"manana", "tarde", "noche"};
    for (int t = 0; t < 15; t++) {
        linea();
        cout << "Dia " << t / 3 + 1 << " de 5 - " << momentos[t % 3];
        mostrarEstado();
        cout << "\nAun no empiezan las clases. Que haces?\n";
        cout << "  1) Casa: dormir y descansar\n  2) Casa: cocinar " << jugador.comida
             << "\n  3) Casa: escuchar musica (" << jugador.musica << ")\n  4) Parque: buscar gente\n"
             << "  5) Vecindario: charlar con la senora Marta\n  6) Tienda: comprar utiles\n"
             << (director == 0 ? "  7) Calle del colegio: conocer Nea Archi\n" : "  7) Pasear frente al colegio\n");
        switch (pedir(7)) {
            case 1: cambiar(jugador.energia, 25); cout << "Descansas. Te sientes mejor.\n"; break;
            case 2: cambiar(jugador.energia, 12); cout << "Cocinas tu " << jugador.comida << " favorita. Delicioso.\n"; break;
            case 3: cambiar(jugador.energia, 5);  cout << "Tu playlist de " << jugador.musica << " te relaja.\n"; break;
            case 4: npc("Leo").relacion += 15; npc("Leo").recuerdos.push_back("parque");
                    cambiar(jugador.social, 4); cout << "Conoces a Leo, que tambien empieza en Nea Archi.\n"; break;
            case 5: cambiar(jugador.reputacion, 3); cambiar(jugador.social, 2);
                    cout << "Marta te cuenta chismes del barrio y te regala galletas.\n"; break;
            case 6: cambiar(jugador.disciplina, 4); cout << "Compras cuadernos y lapices. Te sientes preparado.\n"; break;
            case 7:
                if (director == 0) encuentroDirector();
                else cout << "El edificio se ve enorme... y un poco intimidante.\n";
                break;
        }
        cambiar(jugador.energia, -10);
        pausa();
    }
}

// ===== FASE 2: EVENTOS CON MEMORIA =====
void consecuencia(const string& msg) { cout << "\n>> " << msg << "\n"; }

void evento() {
    linea();
    cout << "EVENTO\n";
    int e = rand() % 8;
    if (e == 5 && anio < 2) e = 6;          // el romance solo desde el 2do ano
    switch (e) {
        case 0: {                           // Sofia
            Npc& s = npc("Sofia");
            if (s.relacion >= 20) cout << "Sofia te guarda un asiento y te sonrie: confia en ti.\n";
            else if (s.recuerda("ignorada")) cout << "Sofia te pide un lapiz, pero te mira con recelo: recuerda que la ignoraste.\n";
            else cout << "Una companera, Sofia, te pide un lapiz.\n";
            cout << "  1) Prestarselo\n  2) Ignorarla\n";
            if (pedir(2) == 1) { s.relacion += 12; s.recuerdos.push_back("ayudada"); cambiar(jugador.social, 3); consecuencia("Sofia te lo agradece."); }
            else { s.relacion -= 10; s.recuerdos.push_back("ignorada"); consecuencia("Sofia se va molesta."); }
            break;
        }
        case 1: {                           // examen sorpresa
            cout << "Examen sorpresa de matematicas!\n  1) Hacerlo honestamente\n  2) Copiar\n";
            if (pedir(2) == 1) {
                bool bien = jugador.disciplina > 40;
                cambiar(jugador.notas, bien ? 7 : 2); cambiar(jugador.disciplina, 2);
                consecuencia(bien ? "Tu disciplina da frutos." : "Sufres, pero lo terminas.");
            } else if (rand() % 2) { cambiar(jugador.notas, 8); consecuencia("Nadie lo noto... esta vez."); }
            else { cambiar(jugador.profesores, -15); cambiar(jugador.reputacion, -5); conflictos++;
                   consecuencia("El profesor te descubre. Quedara en tu registro."); }
            break;
        }
        case 2: {                           // rival Dario
            Npc& d = npc("Dario");
            cout << (d.relacion < -10 ? "Dario, tu rival, vuelve a buscarte en el recreo.\n" : "Dario te empuja en el recreo.\n");
            cout << "  1) Pelear\n  2) Ignorarlo\n  3) Hablarle\n";
            int op = pedir(3);
            if (op == 1) { cambiar(jugador.reputacion, 5); cambiar(jugador.profesores, -8); conflictos++;
                           d.relacion -= 15; d.recuerdos.push_back("pelea"); consecuencia("Todos miran. Cambia tu reputacion... y tu reporte."); }
            else if (op == 2) { cambiar(jugador.disciplina, 3); cambiar(jugador.reputacion, -2); consecuencia("Respiras hondo y te vas."); }
            else if (jugador.social > 40) { d.relacion += 10; cambiar(jugador.social, 3); consecuencia("Tu habilidad social calma la situacion."); }
            else { cambiar(jugador.reputacion, -3); consecuencia("No sabes que decir. Se burla de ti."); }
            break;
        }
        case 3:                             // rumor
            cout << "Corre un rumor sobre ti en los pasillos.\n  1) Desmentirlo con calma\n  2) Ignorarlo\n";
            if (pedir(2) == 1) { cambiar(jugador.reputacion, 3); cambiar(jugador.disciplina, 1); consecuencia("Poco a poco se olvida."); }
            else { cambiar(jugador.reputacion, -3); consecuencia("El rumor crece."); }
            break;
        case 4:                             // profesora Reed
            cout << "La profesora Reed te ofrece ayuda extra despues de clases.\n  1) Aceptar\n  2) Rechazar\n";
            if (pedir(2) == 1) { cambiar(jugador.profesores, 8); cambiar(jugador.notas, 3); cambiar(jugador.energia, -8); consecuencia("Aprendes y ganas su confianza."); }
            else { cambiar(jugador.profesores, -2); consecuencia("Prefieres irte a casa."); }
            break;
        case 5:                             // romance (desde 2do ano)
            cout << "Camila te invita a salir despues de clases.\n  1) Aceptar\n  2) Rechazar amablemente\n";
            if (pedir(2) == 1) { cambiar(jugador.social, 5); cambiar(jugador.notas, -2); cambiar(jugador.energia, -10);
                                 npc("Camila").relacion += 15; npc("Camila").recuerdos.push_back("salieron"); consecuencia("Una tarde que no olvidaras."); }
            else { cambiar(jugador.disciplina, 2); consecuencia("Prefieres concentrarte en otras cosas."); }
            break;
        case 6:                             // proyecto grupal
            cout << "Tus companeros organizan un proyecto grupal.\n  1) Liderar el grupo\n  2) Dejar que otros lo hagan\n";
            if (pedir(2) == 1) { cambiar(jugador.notas, 5); cambiar(jugador.energia, -12); cambiar(jugador.disciplina, 2); consecuencia("Sale muy bien."); }
            else { cambiar(jugador.notas, -2); cambiar(jugador.reputacion, -2); consecuencia("El grupo lo nota."); }
            break;
        case 7:                             // director / acoso
            if (director == 1) { cout << "El director te saluda: aun recuerda tu ayuda con la bicicleta.\n";
                                 cambiar(jugador.profesores, 4); cambiar(jugador.notas, 2); consecuencia("Una pequena ventaja que sumo en silencio."); }
            else if (director == -1) { cout << "El director te mira serio. No olvido que pasaste de largo.\n";
                                       cambiar(jugador.profesores, -3); consecuencia("Se siente incomodo."); }
            else { cout << "Ves a un companero siendo acosado en el patio.\n  1) Intervenir\n  2) Mirar sin hacer nada\n  3) Avisar a un profesor\n";
                   int op = pedir(3);
                   if (op == 1) { cambiar(jugador.social, 3); cambiar(jugador.disciplina, 3); cambiar(jugador.reputacion, jugador.reputacion > 50 ? 4 : -2); consecuencia("Haces lo correcto, aunque cuesta."); }
                   else if (op == 2) { cambiar(jugador.disciplina, -2); consecuencia("Te quedas con un mal sabor de boca."); }
                   else { cambiar(jugador.profesores, 5); consecuencia("El problema se atiende."); } }
            break;
    }
    pausa();
}

// ===== PLAN SEMANAL =====
void planSemana() {
    linea();
    cout << "ANIO " << anio << " de " << ANIOS << " - Semana " << semana << " de " << SEMANAS;
    mostrarEstado();
    cout << "\nComo sera tu semana?\n  1) Estudiar mucho\n  2) Socializar\n  3) Descansar y cuidarte\n"
         << "  4) Faltar a clases\n  5) Meterte en problemas\n";
    switch (pedir(5)) {
        case 1: cambiar(jugador.notas, 6); cambiar(jugador.disciplina, 3); cambiar(jugador.energia, -15); cambiar(jugador.social, -1); break;
        case 2: cambiar(jugador.social, 5); cambiar(jugador.energia, -10); cambiar(jugador.notas, -1); cambiar(jugador.reputacion, 1); break;
        case 3: cambiar(jugador.energia, 25); cambiar(jugador.disciplina, 1); break;
        case 4: ausencias++; cambiar(jugador.notas, -3); cambiar(jugador.energia, 10); cambiar(jugador.disciplina, -3); cambiar(jugador.profesores, -3); break;
        case 5: conflictos++; cambiar(jugador.reputacion, -4); cambiar(jugador.social, 1); cambiar(jugador.notas, -3); cambiar(jugador.profesores, -5); break;
    }
    if (jugador.energia < 20) { cambiar(jugador.notas, -3); cout << "\nEstas agotado: tu rendimiento baja.\n"; }
    evento();
}

// ===== FIN DE ANO =====
void finDeAnio() {
    linea();
    cout << "FIN DEL ANIO " << anio << "\nPromedio anual: " << jugador.notas << "\nObservaciones: "
         << (ausencias > 3 ? "muchas ausencias" : ausencias == 0 ? "asistencia perfecta" : "algunas ausencias") << ", "
         << (conflictos > 2 ? "conflictos frecuentes" : conflictos == 0 ? "ningun conflicto" : "algun conflicto") << ", "
         << (jugador.profesores > 50 ? "buena relacion con profesores" : "relacion distante con profesores") << ".\n";
    if (jugador.notas < 60 && jugador.profesores >= 40 && conflictos <= 2) {
        cout << "\nTu profesora te ofrece una oportunidad de nivelacion.\n  1) Aceptar\n";
        pedir(1);
        jugador.notas = 60;
        cout << "Lo logras. Pasas de anio.\n";
    } else if (jugador.notas < 60) cout << "Pasas con una advertencia.\n";
    historial.push_back(jugador.notas);
    ausencias = 0; conflictos = 0;
    jugador.notas = (jugador.notas + 60) / 2;     // el ano nuevo empieza "casi de cero"
    pausa();
}

// ===== FINAL =====
void final() {
    string perfil;
    if (jugador.notas >= 75 && jugador.social < 40) perfil = "El estudiante brillante pero solitario";
    else if (jugador.social >= 60 && jugador.notas < 55) perfil = "El popular con dificultades academicas";
    else if (jugador.reputacion < 25) perfil = "El problematico";
    else if (jugador.notas >= 70 && jugador.social >= 55) perfil = "El estudiante ejemplar";
    else if (jugador.social < 30) perfil = "El que casi pasa desapercibido";
    else perfil = "El estudiante promedio, con su propia historia";
    linea();
    cout << jugador.nombre << " termino sus " << ANIOS << " anios en Nea Archi.\nPromedios por anio: ";
    for (int p : historial) cout << p << " ";
    cout << "\nPerfil final: " << perfil << "\nDisciplina " << jugador.disciplina << " | Social "
         << jugador.social << " | Reputacion " << jugador.reputacion
         << "\n\nLa perfeccion no es el objetivo. La experiencia es la historia.\n";
}

// ===== PROGRAMA PRINCIPAL =====
int main() {
    srand(time(nullptr));
    prologo();
    crearPersonaje();
    exploracion();
    cout << "\nPrimer dia en Nea Archi. Cada decision cambia lo que pasa despues.\n";
    pausa();
    for (anio = 1; anio <= ANIOS; anio++) {
        for (semana = 1; semana <= SEMANAS; semana++) planSemana();
        finDeAnio();
    }
    final();
    return 0;
}
