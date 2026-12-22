#include "io/Console.h"

#include <cstdio>

#ifdef Q_OS_WIN
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
#endif

namespace sw {

#ifdef Q_OS_WIN
namespace {

/// Reads one line straight from the console as UTF-16. Reading the Windows
/// console through stdin loses non-ASCII characters on several versions;
/// ReadConsoleW doesn't have that problem.
std::optional<QString> readWindowsConsoleLine(HANDLE input)
{
    QString line;
    wchar_t buffer[512];
    while (true) {
        DWORD read = 0;
        if (!ReadConsoleW(input, buffer, DWORD(std::size(buffer)), &read, nullptr) || read == 0)
            return line.isEmpty() ? std::nullopt : std::optional<QString>(line);
        line += QString::fromWCharArray(buffer, int(read));
        if (line.endsWith(QLatin1Char('\n')))
            break;
    }

    while (line.endsWith(QLatin1Char('\n')) || line.endsWith(QLatin1Char('\r')))
        line.chop(1);
    if (line.startsWith(QChar(0x1A))) // Ctrl+Z = end of input
        return std::nullopt;
    return line;
}

} // namespace
#endif

TerminalConsole::TerminalConsole()
    : m_out(stdout)
    , m_in(stdin)
{
#ifdef Q_OS_WIN
    m_previousOutputCodePage = GetConsoleOutputCP();
    m_previousInputCodePage = GetConsoleCP();
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

TerminalConsole::~TerminalConsole()
{
    m_out.flush();
#ifdef Q_OS_WIN
    // Leave the console the way we found it.
    if (m_previousOutputCodePage != 0)
        SetConsoleOutputCP(m_previousOutputCodePage);
    if (m_previousInputCodePage != 0)
        SetConsoleCP(m_previousInputCodePage);
#endif
}

void TerminalConsole::print(const QString& text)
{
    m_out << text;
    m_out.flush();
}

std::optional<QString> TerminalConsole::readLine(const QString& prompt)
{
    if (!prompt.isEmpty())
        print(prompt);

#ifdef Q_OS_WIN
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (input != INVALID_HANDLE_VALUE && GetConsoleMode(input, &mode))
        return readWindowsConsoleLine(input);
    // Otherwise stdin was redirected (pipe/file): use the common path.
#endif

    QString line;
    if (!m_in.readLineInto(&line))
        return std::nullopt;
    return line;
}

} // namespace sw
