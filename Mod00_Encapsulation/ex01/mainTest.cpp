#include "Graph/Graph.hpp"
#include <exception>
#include <ostream>
#include <signal.h>
#include <sstream>

# define GRAPH_SIZE_X 10.0f
# define GRAPH_SIZE_Y 10.0f

enum e_command
{
	CMD_ADD,
	CMD_DELETE,
	CMD_PRINT,
	CMD_PRINT_LINE,
	CMD_PRINT_PNG,
	CMD_INPUT,
	CMD_HELP,
	CMD_CLEAR,
	CMD_END,
	CMD_UNKNOWN
};

static void			handleSigint(int sig);
static void			setupSigint();
static void			drawTitle();
static void			drawHelp();
static e_command	parseCommand(const std::string &line);
static void			cmdAdd(Graph &graph);
static void			cmdDelete(Graph &graph);
static void			cmdPrint(Graph &graph);
static void			cmdPrintLine(Graph &graph);
static void			cmdPrintPng(Graph &graph);
static void			cmdInput(Graph &graph);
static bool			readCoordinate(const std::string &name, float &out);
static void			clearScreen();
static void			cmdClear();

static volatile sig_atomic_t	g_stop = 0;

int main()
{
	std::string	line;
	Graph		graph(Graph::Vector2(GRAPH_SIZE_X, GRAPH_SIZE_Y));
	bool		running = true;

	setupSigint();
	drawTitle();
	while (running && !g_stop)
	{
		std::cout << "> ";
		if (!std::getline(std::cin, line))
			break ;
		try
		{
			switch (parseCommand(line))
			{
				case CMD_ADD:			cmdAdd(graph);			break ;
				case CMD_DELETE:		cmdDelete(graph);		break ;
				case CMD_PRINT:			cmdPrint(graph);		break ;
				case CMD_PRINT_LINE:	cmdPrintLine(graph);	break ;
				case CMD_PRINT_PNG:		cmdPrintPng(graph);		break ;
				case CMD_INPUT:			cmdInput(graph);		break ;
				case CMD_HELP:			drawHelp();				break ;
				case CMD_CLEAR:			cmdClear();				break ;
				case CMD_END:			running = false;		break ;
				case CMD_UNKNOWN:
					if (!line.empty())
						std::cout << "Comando sconosciuto: \"" << line << "\". Scrivi help per l'aiuto." << std::endl;
					break ;
			}
		}
		catch (std::exception &e)
		{
			std::cout << e.what() << std::endl;
		}
	}
	std::cout << "Belin che giostra che è stata";
	std::cout << std::endl;
	return (0);
}

// ----------------------------- OUTPUT -----------------------------

static void drawTitle()
{
	std::cout	<< "I don't Know What I'm Doing 0.0.1\n\n"
				<< "Comandi: add, delete, list, print, input, help, clear, end\n"
				<< std::endl;
}

static void drawHelp()
{
	std::stringstream output;

	output	<< "UTILIZZO:\n"
			<< "	-add:	Chiama il metodo per aggiungere un punto.\n"
			<< "		Verranno chiesti x e y separatamente, per inviare premere ENTER per annullare ESC\n\n"
			<< "	-delete: Rimuove un punto dalla lista di punti aggiunti\n\n"
			<< "	-print: Stampa il grafico con i punti aggiunti fino ad ora\n\n"
			<< "	-print --bonus-line: Stampa il grafico con una linea invece delle X\n"
			<< "			     Consiglio di farlo con punti contigui nel grafico\n\n"
			<< "	-print --bonus-png: Crea il PNG del grafico nella cartella\n\n"
			<< "	-input: Passai il percorso del file input da passare alla costruzione del grafico\n"
			<< "		Deve contere una lista di punti in sequenza separati tra di loro da un '\\n'\n"
			<< "		Ex: \"x:2.0, y:4.6\\nx:3.3, y:7.1\\nx:3.6, y:4.0\"\n\n";

	std::cout << output.str() << std::endl;
}

// ----------------------------- PARSING -----------------------------

static e_command	parseCommand(const std::string &line)
{
	static const struct { const char *name; e_command cmd; } table[] = {
		{"add",					CMD_ADD},
		{"delete",				CMD_DELETE},
		{"print",				CMD_PRINT},
		{"print --bonus-line",	CMD_PRINT_LINE},
		{"print --bonus-png",	CMD_PRINT_PNG},
		{"input",				CMD_INPUT},
		{"help",				CMD_HELP},
		{"clear",				CMD_CLEAR},
		{"end",					CMD_END}
	};

	for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); i++)
		if (line == table[i].name)
			return (table[i].cmd);
	return (CMD_UNKNOWN);
}

// Legge una coordinata: false se l'utente annulla (ESC o riga vuota) o se l'input finisce
static bool	readCoordinate(const std::string &name, float &out)
{
	std::string	line;

	while (!g_stop)
	{
		std::cout << "  " << name << ": ";
		if (!std::getline(std::cin, line) || line.empty()
			|| line.find('\x1b') != std::string::npos)
			return (false);

		std::istringstream	iss(line);
		char				extra;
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
	{
		std::cout << "  Inserimento annullato." << std::endl;
		return ;
	}
	graph.addPoint(Graph::Vector2(x, y));
}

static void	cmdDelete(Graph &graph)
{
	(void)graph;
	std::cout << "delete: non ancora implementato." << std::endl;
}

static void	cmdPrint(Graph &graph)
{
	clearScreen();
	graph.printGraph();
}

static void	cmdPrintLine(Graph &graph)
{
	(void)graph;
	std::cout << "print --bonus-line: non ancora implementato." << std::endl;
}

static void	cmdPrintPng(Graph &graph)
{
	(void)graph;
	std::cout << "print --bonus-png: non ancora implementato." << std::endl;
}

static void	cmdInput(Graph &graph)
{
	(void)graph;
	std::cout << "input: non ancora implementato." << std::endl;
}

static void cmdClear()
{
	clearScreen();
}

// ----------------------------- SEGNALI -----------------------------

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