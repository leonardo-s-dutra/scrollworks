#pragma once

#include <QString>
#include <QTextStream>
#include <optional>

namespace sw {

/// Text input/output abstraction.
///
/// The game depends on this interface rather than on the terminal directly,
/// which makes it possible to swap the implementation (automated tests with
/// scripted input, a remote interface, session recording...).
class IConsole
{
public:
    virtual ~IConsole() = default;

    virtual void print(const QString& text) = 0;
    virtual void println(const QString& text = {}) { print(text + QLatin1Char('\n')); }

    /// Reads one line; nullopt at end of input (EOF / Ctrl+Z / Ctrl+D).
    virtual std::optional<QString> readLine(const QString& prompt = {}) = 0;
};

/// Terminal (stdin/stdout) implementation with UTF-8 support, including on
/// the Windows console.
class TerminalConsole final : public IConsole
{
public:
    TerminalConsole();
    ~TerminalConsole() override;

    TerminalConsole(const TerminalConsole&) = delete;
    TerminalConsole& operator=(const TerminalConsole&) = delete;

    void print(const QString& text) override;
    std::optional<QString> readLine(const QString& prompt = {}) override;

private:
    QTextStream m_out;
    QTextStream m_in;
    unsigned int m_previousOutputCodePage = 0;
    unsigned int m_previousInputCodePage = 0;
};

} // namespace sw
