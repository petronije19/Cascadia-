#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QPushButton>
#include <QIcon>

class Settings : public QDialog
{
    Q_OBJECT

public:
    explicit Settings(QWidget *parent = nullptr);
    ~Settings();

private slots:
    void toggleMusic();
    void increaseVolume();
    void decreaseVolume();

private:
    QMediaPlayer *m_mediaPlayer;
    QAudioOutput *m_audioOutput;
    QPushButton *toggleButton;
    QPushButton *increaseButton;
    QPushButton *decreaseButton;
    bool isMusicPlaying;

    void updateToggleIcon();
};

#endif // SETTINGS_H
