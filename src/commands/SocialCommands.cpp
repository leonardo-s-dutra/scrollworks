#include "commands/SocialCommands.h"

#include "core/Npc.h"
#include "core/World.h"
#include "dialogue/DialogueRunner.h"
#include "engine/GameContext.h"
#include "io/Console.h"

namespace sw {

TalkCommand::TalkCommand()
    : Command({QStringLiteral("talk"), QStringLiteral("speak"), QStringLiteral("chat")},
              QStringLiteral("talk to <character>"),
              QStringLiteral("Starts a conversation with someone."))
{
}

void TalkCommand::execute(GameContext& context, const ParsedCommand& command)
{
    IConsole& console = context.console();
    if (command.directObject.isEmpty()) {
        console.println(QStringLiteral("Talk to whom?"));
        return;
    }

    const Npc* npc = context.scope().findNpc(command.directObject);
    if (!npc) {
        reportNotFound(context, command.directObject);
        return;
    }

    const DialogueTree* tree = context.world().dialogue(npc->dialogueId());
    if (!tree) {
        console.println(QStringLiteral("%1 doesn't seem interested in talking.").arg(npc->definite(true)));
        return;
    }

    DialogueRunner(console).run(*tree, *npc);
}

} // namespace sw
