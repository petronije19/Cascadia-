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
    QPushButton *getToggleButton() const;
    QPushButton *getIncreaseButton() const;
    QPushButton *getDecreaseButton() const;

private slots:
    void toggleMusic();
    void increaseVolume();
    void decreaseVolume();

private:
    QMediaPlayer *m_mediaPlayer;
    QAudioOutput *m_audioOutput;
    bool isMusicPlaying;
    QPushButton *toggleButton;
    QPushButton *increaseButton;
    QPushButton *decreaseButton;

    void updateToggleIcon();
};

#endif // SETTINGS_H
