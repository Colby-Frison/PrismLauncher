// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (C) 2026 Prism Launcher Contributors
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "LaunchUiHints.h"

#include <QDebug>

namespace LaunchUiHints {

struct PresentedOutcome {
    InstanceWindowHint hint;
    bool accepted = false;
};

PresentedOutcome presentOutcome(LaunchCoordinator::LaunchOutcome outcome)
{
    PresentedOutcome presented;
    switch (outcome) {
        case LaunchCoordinator::LaunchOutcome::ShowConsoleBecauseRunning:
            presented.hint.open = true;
            presented.hint.page = QStringLiteral("console");
            presented.accepted = true;
            break;
        case LaunchCoordinator::LaunchOutcome::ShowInstanceBecauseEditable:
            presented.hint.open = true;
            presented.accepted = true;
            break;
        case LaunchCoordinator::LaunchOutcome::Started:
            presented.accepted = true;
            break;
        case LaunchCoordinator::LaunchOutcome::BlockedByUpdate:
        case LaunchCoordinator::LaunchOutcome::Rejected:
            break;
    }
    return presented;
}

InstanceWindowHint instanceWindowHintFor(LaunchCoordinator::LaunchOutcome outcome)
{
    return presentOutcome(outcome).hint;
}

bool launchAccepted(LaunchCoordinator::LaunchOutcome outcome)
{
    return presentOutcome(outcome).accepted;
}

bool handleLaunchOutcome(LaunchCoordinator::LaunchOutcome outcome,
                         const std::function<void(const InstanceWindowHint&)>& onShowWindow)
{
    if (outcome == LaunchCoordinator::LaunchOutcome::BlockedByUpdate) {
        qDebug() << "Cannot launch instances while an update is running. Please try again when updates are completed.";
    }
    const auto windowHint = instanceWindowHintFor(outcome);
    if (windowHint.open && onShowWindow) {
        onShowWindow(windowHint);
    }
    return launchAccepted(outcome);
}

}  // namespace LaunchUiHints
