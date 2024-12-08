#include "settings.h"
#include <QIcon>
#include <QUrl>
#include <QVBoxLayout>
#include <QHBoxLayout>

Settings::Settings(QWidget *parent)
    : QDialog(parent), m_mediaPlayer(new QMediaPlayer(this)), m_audioOutput(new QAudioOutput(this)), isMusicPlaying(true)
{
    m_mediaPlayer->setAudioOutput(m_audioOutput);
    m_audioOutput->setVolume(0.5);
    m_mediaPlayer->setSource(QUrl("qrc:/resources/icons and sound/sound.mp3"));
    m_mediaPlayer->play();

    toggleButton = new QPushButton();
    toggleButton->setFixedSize(50, 50);
    toggleButton->setIcon(QIcon("://resources/icons and sound/turn_on.png"));

    increaseButton = new QPushButton("+");
    increaseButton->setFixedSize(50, 50);

    decreaseButton = new QPushButton("-");
    decreaseButton->setFixedSize(50, 50);

    volumeLabel = new QLabel("50%");
    volumeLabel->setAlignment(Qt::AlignCenter);

    backButton = new QPushButton("Back");
    backButton->setFixedSize(100, 50);


    connect(toggleButton, &QPushButton::clicked, this, &Settings::toggleMusic);
    connect(increaseButton, &QPushButton::clicked, this, &Settings::increaseVolume);
    connect(decreaseButton, &QPushButton::clicked, this, &Settings::decreaseVolume);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *volumeLayout = new QHBoxLayout();
    volumeLayout->addWidget(decreaseButton);
    volumeLayout->addWidget(volumeLabel);
    volumeLayout->addWidget(increaseButton);

    mainLayout->addWidget(toggleButton, 0, Qt::AlignCenter);
    mainLayout->addLayout(volumeLayout);
    mainLayout->addWidget(backButton, 0, Qt::AlignCenter);

    setLayout(mainLayout);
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

QLabel *Settings::getVolumeLabel() const
{
    return volumeLabel;
}

void Settings::increaseVolume()
{
    int currentVolume = static_cast<int>(m_audioOutput->volume() * 100);
    if (currentVolume < 100) {
        currentVolume += 10;
        m_audioOutput->setVolume(currentVolume / 100.0);
        volumeLabel->setText(QString::number(currentVolume) + "%");
    }
}

void Settings::decreaseVolume()
{
    int currentVolume = static_cast<int>(m_audioOutput->volume() * 100);
    if (currentVolume > 0) {
        currentVolume -= 10;
        m_audioOutput->setVolume(currentVolume / 100.0);
        volumeLabel->setText(QString::number(currentVolume) + "%");
    }
}


QPushButton *Settings::getDecreaseButton() const
{
    return decreaseButton;
}

QPushButton *Settings::getIncreaseButton() const
{
    return increaseButton;
}

QPushButton *Settings::getToggleButton() const
{
    return toggleButton;
}

QPushButton *Settings::getBackButton() const
{
    return backButton;
}

void Settings::updateToggleIcon()
{
    if (isMusicPlaying) {
        toggleButton->setIcon(QIcon("://resources/icons and sound/turn_on.png"));
    } else {
        toggleButton->setIcon(QIcon("://resources/icons and sound/turn_off.png"));
    }
}
