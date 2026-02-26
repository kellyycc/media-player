#ifndef LYRICWIDGET_H
#define LYRICWIDGET_H

#include <QWidget>
#include<QListWidget>
#include"volume.h"

namespace Ui {
class lyricWidget;
}

class lyricWidget : public QWidget
{
    Q_OBJECT
protected:
     bool eventFilter(QObject *obj, QEvent *event) override;
signals:
    void showMax();
    void showMin();
    void close();
    void coverArtRequest();
    void nextRequset();
    void prevRequest();
    void modRequest();
    void volumeRequest();
    void setVolume(int val);
    void setMute();
    void recoverVolume();
    void isPlayRequset();
    void sliderRelessed(int val);
    void sliderMoved(int val);
    void showListRequest();
    void loveRequest();
public:
    explicit lyricWidget(QWidget *parent = nullptr);
    ~lyricWidget();
    std::map<qint64, QString> lyrics;
    std::map<qint64, QString>::iterator currentLyric;
    void setListLimit(QListWidget* list, int rows);
    void loadLyrics(const QString &path);
    void update();
    std::map<qint64, QString> parseLrcWithMap(const QString &filePath);
    void init(QString file);
    void onPosChanged(int val,QString t);
    QPixmap pix;
    int playMod=0;
    bool isPlaying=false;
    volume * volumeWidget;
    bool isSeeking=false;
    bool isLoved=false;
    QString text;
    QString durationText;
    QString titleText;
public slots:
    void syncLyrics(qint64 position);
    void musicSliderPressed();

private slots:
    void on_minBtn_clicked();
    void on_maxBtn_clicked();
    void on_closeBtn_clicked();
    void on_closeBtn_2_clicked();
    void on_close2Btn_clicked();
    void on_fileBtn_clicked();
    void on_nextBtn_clicked();
    void on_preBtn_clicked();
    void on_modBtn_clicked();
    void on_volumeBtn_clicked();
    void on_playBtn_clicked();

    void on_playListBtn_clicked();

    void on_isLoveBtn_clicked();

private:
    Ui::lyricWidget *ui;
};

#endif // LYRICWIDGET_H

