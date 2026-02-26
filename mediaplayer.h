#ifndef MEDIAPLAYER_H
#define MEDIAPLAYER_H

#include <QObject>
#include<QMediaPlayer>
#include<QPixmap>

class mediaPlayer : public QObject
{
    Q_OBJECT
public:
    explicit mediaPlayer(QObject *parent = nullptr);
    void setUrl(QString filepath);
    void play();
    void pause();
    bool isPlay();
    void setVolume(int v);
    QString currentUrl="";
    int duration();
    void setPosition(int val);
    QString currentMediaPath();
signals:
    void statusChanged(QMediaPlayer::MediaStatus status);
    void stateChanged(QMediaPlayer::State state);
    void posChanged(qint64 val);
    void durationChanged(qint64 duration);
private:
    QMediaPlayer * player;

};

#endif // MEDIAPLAYER_H
