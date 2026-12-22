#include "engine/Game.h"
#include "io/Console.h"
#include "loader/WorldLoader.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QFileInfo>
#include <QTextStream>

#include <cstdio>
#include <cstdlib>

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName(QStringLiteral("Scrollworks"));
    QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));

    QCommandLineParser cli;
    cli.setApplicationDescription(
        QStringLiteral("Scrollworks - a text adventure engine")
    );
    cli.addHelpOption();
    cli.addVersionOption();
    cli.addPositionalArgument(
        QStringLiteral("world"),
        QStringLiteral("World JSON file to play (e.g. examples/forgotten-manor.json)."),
        QStringLiteral("<world.json>")
    );
    cli.process(app);

    QTextStream err(stderr);
    const QString program = QFileInfo(QCoreApplication::applicationFilePath()).completeBaseName();

    const QStringList args = cli.positionalArguments();
    if (args.isEmpty()) {
        err << "Error: no world file given.\n"
            << "Usage: " << program << " <world.json>\n"
            << "Example: " << program << " examples/forgotten-manor.json\n"
            << "Run '" << program << " --help' for more information.\n";
        return EXIT_FAILURE;
    }
    if (args.size() > 1) {
        err << "Error: expected a single world file, got " << args.size() << ".\n"
            << "Usage: " << program << " <world.json>\n";
        return EXIT_FAILURE;
    }

    QString error;
    auto world = sw::WorldLoader().loadFromFile(args.first(), &error);
    if (!world) {
        err << "Failed to load the world: " << error << '\n';
        return EXIT_FAILURE;
    }

    sw::TerminalConsole console;

    // The game loop is synchronous (it blocks reading stdin), so we don't call
    // app.exec(). QCoreApplication is there for Qt's services (arguments,
    // paths, encoding...).
    sw::Game game(std::move(world), console);
    return game.run();
}
