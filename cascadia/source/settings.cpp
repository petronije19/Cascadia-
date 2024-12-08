#include "settings.h"
#include <QIcon>

Settings::Settings(QWidget *parent)
    : QDialog(parent), m_mediaPlayer(new QMediaPlayer(this)), m_audioOutput(new QAudioOutput(this)), isMusicPlaying(false)
{
    m_mediaPlayer->setAudioOutput(m_audioOutput);
    m_mediaPlayer->setSource(QUrl::fromUserInput("://resources/icons and sound/sound.mp3"));

    connect(toggleButton, &QPushButton::clicked, this, &Settings::toggleMusic);
    connect(increaseButton, &QPushButton::clicked, this, &Settings::increaseVolume);
    connect(decreaseButton, &QPushButton::clicked, this, &Settings::decreaseVolume);

    updateToggleIcon();
}

Settings::~Settings()
{
    delete m_mediaPlayer;
    delete m_audioOutput;
}

void Settings::toggleMusic()
{
    if (isMusicPlaying) {
        m_mediaPlayer->stop();
    } else {
        m_mediaPlayer->play();
    }
    isMusicPlaying = !isMusicPlaying;
    updateToggleIcon();
}

void Settings::increaseVolume()
{
    int currentVolume = static_cast<int>(m_audioOutput->volume() * 100);
    if (currentVolume < 100) {
        currentVolume += 10;
        m_audioOutput->setVolume(currentVolume / 100.0);
    }
}

void Settings::decreaseVolume()
{
    int currentVolume = static_cast<int>(m_audioOutput->volume() * 100);
    if (currentVolume > 0) {
        currentVolume -= 10;
        m_audioOutput->setVolume(currentVolume / 100.0);
    }
}

void Settings::updateToggleIcon()
{
    if (isMusicPlaying) {
        toggleButton->setIcon(QIcon("://resources/icons and sound/turn_on.png"));
    } else {
        toggleButton->setIcon(QIcon("://resources/icons and sound/turn_off.png"));
    }
}
