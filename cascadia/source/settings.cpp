#include "settings.h"

#include <QHBoxLayout>
#include <QIcon>
#include <QUrl>
#include <QVBoxLayout>

Settings::Settings(QWidget* parent)
    : QDialog(parent),
      m_mediaPlayer(new QMediaPlayer(this)),
      m_audioOutput(new QAudioOutput(this)),
      isMusicPlaying(true) {
    m_mediaPlayer->setAudioOutput(m_audioOutput);
    m_audioOutput->setVolume(0);  // TODO: postaviti na 0.5

    QUrl mediaUrl("qrc:/resources/icons and sound/sound.mp3");
    m_mediaPlayer->setSource(mediaUrl);
    m_mediaPlayer->play();

    toggleButton = new QPushButton();
    toggleButton->setFixedSize(100, 40);
    toggleButton->setIcon(QIcon("://resources/icons and sound/turn_on.png"));

    increaseButton = new QPushButton("+");
    increaseButton->setFixedSize(80, 50);

    decreaseButton = new QPushButton("-");
    decreaseButton->setFixedSize(80, 50);

    volumeLabel = new QLabel("50%");
    volumeLabel->setAlignment(Qt::AlignCenter);
    volumeLabel->setFixedSize(50, 50);

    backButton = new QPushButton("Back");
    backButton->setFixedSize(150, 50);
}

Settings::~Settings() {
    delete m_mediaPlayer;
    delete m_audioOutput;
}

void Settings::toggleMusic() {
    if (isMusicPlaying) {
        m_mediaPlayer->stop();
    } else {
        m_mediaPlayer->play();
    }
    isMusicPlaying = !isMusicPlaying;
    updateToggleIcon();
}

QLabel* Settings::getVolumeLabel() const { return volumeLabel; }

void Settings::increaseVolume() {
    int currentVolume = static_cast<int>(m_audioOutput->volume() * 100);
    if (currentVolume < 100) {
        currentVolume += 10;
        m_audioOutput->setVolume(currentVolume / 100.0);
        volumeLabel->setText(QString::number(currentVolume) + "%");
    }
}

void Settings::decreaseVolume() {
    int currentVolume = static_cast<int>(m_audioOutput->volume() * 100);
    if (currentVolume > 0) {
        currentVolume -= 10;
        m_audioOutput->setVolume(currentVolume / 100.0);
        volumeLabel->setText(QString::number(currentVolume) + "%");
    }
}

QPushButton* Settings::getDecreaseButton() const { return decreaseButton; }

QPushButton* Settings::getIncreaseButton() const { return increaseButton; }

QPushButton* Settings::getToggleButton() const { return toggleButton; }

QPushButton* Settings::getBackButton() const { return backButton; }

void Settings::updateToggleIcon() {
    if (isMusicPlaying) {
        toggleButton->setIcon(QIcon("://resources/icons and sound/turn_on.png"));
    } else {
        toggleButton->setIcon(QIcon("://resources/icons and sound/turn_off.png"));
    }
}
