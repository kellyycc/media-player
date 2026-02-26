#include "mediaplayer.h"
#include<QUrl>
mediaPlayer::mediaPlayer(QObject *parent) : QObject(parent)
{
  player=new QMediaPlayer;
  connect(player,&QMediaPlayer::mediaStatusChanged,this,[=](QMediaPlayer::MediaStatus status){
      emit  statusChanged(status);
  });
  connect(player,&QMediaPlayer::positionChanged,this,[=](int val){
      emit posChanged(val);
  });
  connect(player,&QMediaPlayer::durationChanged,this,[=](qint64 val){
      emit durationChanged(val);
  });
  connect(player,&QMediaPlayer::stateChanged,this,[=](QMediaPlayer::State state){
      emit stateChanged(state);
  });

}

void mediaPlayer::setUrl(QString filepath) {
    if(currentUrl == filepath) return;  // 已经加载完成，无需重复加载
    currentUrl = filepath;
    player->setMedia(QUrl::fromLocalFile(filepath));
}
void mediaPlayer::play(){
    player->play();
}

void mediaPlayer::pause(){
    player->pause();
}

bool mediaPlayer:: isPlay(){
    if(player->state()==QMediaPlayer::PlayingState){
        return true;
    }
    return false;
}

void mediaPlayer::setVolume(int v){
    player->setVolume(v);
}

int mediaPlayer::duration(){
    return player->duration();
}

void mediaPlayer::setPosition(int val){
    player->setPosition(val);
}

QString mediaPlayer::currentMediaPath(){
    return player->currentMedia().canonicalUrl().toLocalFile();
}
