#pragma once

#include <QString>
#include <utility>

namespace sw {

/// Outcome of a domain action (opening a door, lighting a torch...).
///
/// World classes never write to the terminal: they return an ActionResult
/// and the command layer decides how to present it. This keeps the model
/// independent from the user interface (and easy to test).
struct ActionResult
{
    bool success = false;
    QString message;

    static ActionResult ok(QString message) { return {true, std::move(message)}; }
    static ActionResult fail(QString message) { return {false, std::move(message)}; }
};

} // namespace sw
