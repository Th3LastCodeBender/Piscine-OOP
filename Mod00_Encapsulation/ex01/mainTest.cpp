#include "Graph/Graph.hpp"
#include <signal.h>

# define GRAPH_SIZE_X 9.0f
# define GRAPH_SIZE_Y 9.0f

static volatile sig_atomic_t	g_stop = 0;

// ----------------------------- UTILS -----------------------------

static void	handleSigint(int sig)
{
	(void)sig;
	g_stop = 1;
}

static void	setupSigint()
{
	struct sigaction	sa;

	sa.sa_handler = handleSigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
}

static void	clearScreen()
{
	std::cout << "\033[2J\033[3J\033[H" << std::flush;
}

static void	drawHelp()
{
	std::cout	<< "UTILIZZO:\n"
				<< "	-add:	Chiama il metodo per aggiungere un punto.\n"
				<< "		Verranno chiesti x e y separatamente, per inviare premere ENTER per annullare ESC\n\n"
				<< "	-delete: Rimuove un punto dalla lista di punti aggiunti\n\n"
				<< "	-list: Elenca i punti aggiunti fino ad ora\n\n"
				<< "	-print: Stampa il grafico con i punti aggiunti fino ad ora\n\n"
				<< "	-print --bonus-line: Stampa il grafico con una linea invece delle X\n"
				<< "			     Consiglio di farlo con punti contigui nel grafico\n\n"
				<< "	-print --bonus-png: Crea il PNG del grafico nella cartella\n\n"
				<< "	-input: Passai il percorso del file input da passare alla costruzione del grafico\n"
				<< "		Deve contere una lista di punti in sequenza separati tra di loro da un '\\n'\n"
				<< "		Ex: \"x:2.0, y:4.6\\nx:3.3, y:7.1\\nx:3.6, y:4.0\"\n\n"
				<< std::endl;
}

// Legge una coordinata: false se l'utente annulla (ESC o riga vuota) o se l'input finisce
static bool	readCoordinate(const std::string &name, float &out)
{
	std::string	line;
	char		extra;

	while (!g_stop)
	{
		std::cout << "  " << name << ": ";
		if (!std::getline(std::cin, line) || line.empty()
			|| line.find('\x1b') != std::string::npos)
			return (false);

		std::istringstream	iss(line);
		if (iss >> out && !(iss >> extra))
			return (true);
		std::cout << "  Valore non valido, inserisci un numero." << std::endl;
	}
	return (false);
}

// ----------------------------- COMANDI -----------------------------

static void	cmdAdd(Graph &graph)
{
	float	x;
	float	y;

	if (!readCoordinate("x", x) || !readCoordinate("y", y))
		std::cout << "  Inserimento annullato." << std::endl;
	else
		graph.addPoint(Graph::Vector2(x, y));
}

// Esegue un comando: false quando bisogna uscire
static bool	runCommand(Graph &graph, const std::string &line)
{
	if (line == "add")
		cmdAdd(graph);
	else if (line == "print" || line == "print --bonus-line" || line == "print --bonus-png")
	{
		clearScreen();
		graph.printCall(line == "print" ? "Classic" : line == "print --bonus-line" ? "Bonus" : "PNG");
	}
	else if (line == "list")
		graph.printPoints();
	else if (line == "delete" || line == "input")
		std::cout << line << ": non ancora implementato." << std::endl;
	else if (line == "help")
		drawHelp();
	else if (line == "clear")
		clearScreen();
	else if (line == "end")
		return (false);
	else if (!line.empty())
		std::cout << "Comando sconosciuto: \"" << line << "\". Scrivi help per l'aiuto." << std::endl;
	return (true);
}

// ----------------------------- MAIN -----------------------------

int main()
{
	try
	{
		Graph		graph(Graph::Vector2(GRAPH_SIZE_X, GRAPH_SIZE_Y));
		std::string	line;
		bool		running = true;

		setupSigint();
		std::cout	<< "I don't Know What I'm Doing 0.0.1\n\n"
					<< "Comandi: add, delete, list, print, input, help, clear, end\n" << std::endl;
		while (running && !g_stop)
		{
			std::cout << "> ";
			if (!std::getline(std::cin, line))
				break ;
			try
			{
				running = runCommand(graph, line);
			}
			catch (std::exception &e)
			{
				std::cout << e.what() << std::endl;
			}
		}
	}
	catch (std::exception &e)
	{
		std::cerr << "Errore nella creazione del grafico: " << e.what() << std::endl;
		return (1);
	}
	std::cout << "\nBelin che giostra che è stata\nBacini!" << std::endl;
	return (0);
}
