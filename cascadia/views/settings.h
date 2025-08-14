#ifndef SETTINGS_H
#define SETTINGS_H

#include <QAudioOutput>
#include <QDialog>
#include <QLabel>
#include <QMediaPlayer>
#include <QPushButton>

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

  public slots:
    void toggleMusic();
    void increaseVolume();
    void decreaseVolume();

  private:
    void updateToggleIcon();

    QPushButton *toggleButton;
    QPushButton *increaseButton;
    QPushButton *decreaseButton;
    QPushButton *backButton;
    QLabel      *volumeLabel;

    QMediaPlayer *m_mediaPlayer;
    QAudioOutput *m_audioOutput;
    bool          isMusicPlaying;
};

#endif // SETTINGS_H
