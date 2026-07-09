#include <QGuiApplication>
#include <QProcess>
#include <QScreen>

#include "x.hpp"

X::X()
{
    this->screen = QGuiApplication::primaryScreen();
}

bool X::supported()
{
    if (this->screen != nullptr) {
        // Check that we can execute xrandr
        QProcess process(this);
        process.start("xrandr", {"--version"});
        process.waitForFinished();
        return process.exitCode() == 0;
    }
    return false;
}

uint8_t X::priority()
{
    return 2;
}

void X::set(int brightness)
{
    if (this->screen != nullptr) {
        QProcess process(this);
        process.start("xrandr", {"--output", this->screen->name(), "--brightness", QString::number(brightness / 255.0)});
        process.waitForFinished();
    }
}
