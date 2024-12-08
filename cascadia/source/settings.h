#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QMediaPlayer>
#include <QAudioOutput>

class Settings : public QDialog
{
    Q_OBJECT

public:
    explicit Settings(QWidget *parent = nullptr);
    ~Settings();

    QPushButton *getDecreaseButton() const;
    QPushButton *getIncreaseButton() const;
    QPushButton *getToggleButton() const;
    QPushButton *getBackButton() const;

    QLabel *getVolumeLabel() const;

private slots:
    void toggleMusic();
    void increaseVolume();
    void decreaseVolume();


private:
    void updateToggleIcon();

    QPushButton *toggleButton;
    QPushButton *increaseButton;
    QPushButton *decreaseButton;
    QPushButton *backButton;
    QLabel *volumeLabel;

    QMediaPlayer *m_mediaPlayer;
    QAudioOutput *m_audioOutput;
    bool isMusicPlaying;
};

#endif // SETTINGS_H
