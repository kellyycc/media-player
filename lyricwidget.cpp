#include "lyricwidget.h"
#include "ui_lyricwidget.h"
#include<QFile>
#include<QFileDialog>
#include<QEvent>
#include<QStandardPaths>
#include<QDebug>
#include<QPixmap>
lyricWidget::lyricWidget(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::lyricWidget)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint);
    volumeWidget=new volume(this);
    volumeWidget->hide();
    this->setStyleSheet("background-color:white");
    ui->minBtn->setStyleSheet("QPushButton{border-image:url(:/icon/3.png);}"
                              "QPushButton:hover{border-image:url(:/icon/4.png);}");
    ui->maxBtn->setStyleSheet("QPushButton{border-image:url(:/icon/5.png);}"
                              "QPushButton:hover{border-image:url(:/icon/6.png);}");
    ui->closeBtn->setStyleSheet("QPushButton{border-image:url(:/icon/9.png);}"
                                "QPushButton:hover{border-image:url(:/icon/10.png);}");
    ui->closeBtn_2->setStyleSheet("QPushButton{border-image:url(:/icon/clo.png);}"
                                "QPushButton:hover{border-image:url(:/icon/clo1.png);}");
    ui->close2Btn->setStyleSheet("QPushButton{border-image:url(:/icon/clo11.png);}"
                                "QPushButton:hover{border-image:url(:/icon/clo12.png);}");

    ui->fileBtn->installEventFilter(this);
    ui->fileBtn->setIcon(QIcon(":/icon/file2.png"));
    ui->preBtn->setIcon(QIcon(":/icon/44.png"));
    ui->preBtn->installEventFilter(this);
    ui->playBtn->setIcon(QIcon(":/icon/42.png"));
    ui->nextBtn->setIcon(QIcon(":/icon/46.png"));
    ui->nextBtn->installEventFilter(this);
    ui->modBtn->setIcon(QIcon(":/icon/36.png"));
    ui->modBtn->installEventFilter(this);
    ui->volumeBtn->setIcon(QIcon(":/icon/33.png"));
    ui->volumeBtn->installEventFilter(this);
    ui->playListBtn->setIcon(QIcon(":/icon/52.png"));
    ui->playListBtn->installEventFilter(this);
    ui->isLoveBtn->setIcon(QIcon(":/icon/love.png"));
    ui->commentBtn->setIcon(QIcon(":/icon/comment.png"));
    ui->morebtn->setIcon(QIcon(":/icon/more.png"));

    connect(volumeWidget,&volume::moved,this,[=](int val){
        emit setVolume(val);
    });
    connect(volumeWidget,&volume::Mute,this,[=](){
        emit setMute();
    });
    connect(volumeWidget,&volume::Recover,this,[=](){
        emit recoverVolume();
    });
    connect(ui->musicSlider,&QSlider::sliderPressed,this,&lyricWidget::musicSliderPressed);
    connect(ui->musicSlider,&QSlider::sliderMoved,this,[=](int val){
        if(isSeeking){
            emit sliderMoved(val);
        }
        ui->curTimelabel->setText(text);
    });
    connect(ui->musicSlider,&QSlider::sliderReleased,this,[=](){
        int pos = ui->musicSlider->value();
        emit sliderRelessed(pos);
    });


}

lyricWidget::~lyricWidget()
{
    delete ui;
}

void lyricWidget::on_minBtn_clicked()
{
   emit showMin();
}

void lyricWidget::on_maxBtn_clicked()
{
  emit showMax();
}

void lyricWidget::on_closeBtn_clicked()
{
   emit close();
}

void lyricWidget::on_closeBtn_2_clicked()
{
    this->hide();
}

void lyricWidget::on_close2Btn_clicked()
{
     this->hide();
}

std::map<qint64, QString>  lyricWidget::parseLrcWithMap(const QString &filePath)//读取歌词文件
{
    std::map<qint64, QString> result;
    result[-1] = "   未找到歌词文件";

    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return result;

    while(!file.atEnd())
    {
        QString line = QString::fromUtf8(file.readLine()).trimmed();
        if(!line.startsWith("[")) continue;

        // 正则匹配时间戳
        QRegExp rx("\\[(\\d+):(\\d+\\.\\d+)\\]");
        int pos = rx.indexIn(line);
        if(pos < 0) continue;

        QString min = rx.cap(1);
        QString sec = rx.cap(2);

        qint64 ms = min.toInt()*60000 + static_cast<int>(sec.toFloat()*1000);

        QString text = line.mid(pos + rx.matchedLength()).trimmed();

        result.insert({ms, text});
    } 
    return result;
}

void lyricWidget::loadLyrics(const QString &path)//添加到list
{
    lyrics = parseLrcWithMap(path);
    ui->lrcListWidget->clear();

    for(auto &p : lyrics)
        ui->lrcListWidget->addItem(p.second);

    currentLyric = lyrics.begin();
}

void lyricWidget::syncLyrics(qint64 position)//同步
{
    if(lyrics.empty()) return;

    // --- map 的 lower_bound 查找 ---
    auto it = lyrics.upper_bound(position);

    if(it == lyrics.begin())
        return; // 播放进度还没到第一句

    --it; // 移动到 <= position 的最后一句

    if(currentLyric == it)
        return; // 没变化，不更新

    currentLyric = it;

    int index = std::distance(lyrics.begin(), it);

    ui->lrcListWidget->setCurrentRow(index);
    ui->lrcListWidget->scrollToItem(
        ui->lrcListWidget->item(index),
        QAbstractItemView::PositionAtCenter
    );
}

void lyricWidget::setListLimit(QListWidget* list, int rows)
{

    int h = list->sizeHintForRow(0);
    if (h <= 0) h = 480;  // 默认行高
    list->setFixedHeight(h * rows);
    list->setFixedHeight(h * rows);
    list->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    list->setFont(QFont("Microsoft YaHei UI", 14));
    list->setStyleSheet(
           "QListWidget { "
           "    outline: 0; "                       // 完全去掉焦点外框
           "} "
           "QListWidget::item { "
           "    border: none; " // 去掉 item 自身边框
           "} "
           "QListWidget::item:selected { "
           "    color: green; "
           "    background: transparent; " // 保持透明背景
           "    font-size: 18pt; "
           "    font-weight: bold; "
           "} "
           "QListWidget::item:focus { "
           "    outline: none; "
           "    border: none; "                     // 去掉选中虚线框
           "}"
       );
    connect(list, &QListWidget::itemSelectionChanged, this, [=](){//调整选中字体时大小
        for (int i = 0; i < list->count(); ++i) {
            QListWidgetItem *item = list->item(i);

            if (item->isSelected()) {
                QFont f = list->font();
                f.setPointSize(16);
                f.setBold(true);
                item->setFont(f);
            } else {
                QFont f = list->font();
                f.setPointSize(14);
                f.setBold(false);
                item->setFont(f);
            }
        }
    });

}

void lyricWidget::init(QString filepath){
    emit coverArtRequest();
    loadLyrics(filepath);
    setListLimit(ui->lrcListWidget,15);
    pix.scaled(330, 330, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->coverLabel->setPixmap(pix);
    ui->curTimelabel->setText("00:00");
    ui->durLabel->setText(durationText);
    ui->musicSlider->setValue(0);
    ui->musicNamelabel->setText(titleText);
    update();
}

void lyricWidget::on_fileBtn_clicked()
{
    QString filter = "歌词文件 (*.lrc);;所有文件 (*.*)";

    QString filepath = QFileDialog::getOpenFileName(
        this,
        "选择歌词文件",
        QStandardPaths::writableLocation(QStandardPaths::MusicLocation),
        filter
    );
    if (filepath.isEmpty()) {
        qDebug() << "用户取消选择，或文件路径无效";
        return;
    }
    init(filepath);
}

bool lyricWidget::eventFilter(QObject *obj, QEvent *event){
    if(obj==ui->fileBtn){
        if(event->type()==QEvent::Enter){
                     ui->fileBtn->setIcon(QIcon(":/icon/file1.png"));
                }else if(event->type()==QEvent::Leave){
                     ui->fileBtn->setIcon(QIcon(":/icon/file2.png"));
                }
    }else if(obj==ui->preBtn){
        if(event->type()==QEvent::Enter){
              ui->preBtn->setIcon(QIcon(":/icon/45.png"));
        }else if(event->type()==QEvent::Leave){
              ui->preBtn->setIcon(QIcon(":/icon/44.png"));
        }
    }else if(obj==ui->nextBtn){
        if(event->type()==QEvent::Enter){
              ui->nextBtn->setIcon(QIcon(":/icon/47.png"));
        }else if(event->type()==QEvent::Leave){
              ui->nextBtn->setIcon(QIcon(":/icon/46.png"));
        }
    }else if(obj==ui->modBtn&&playMod==0){
        if(event->type()==QEvent::Enter){
              ui->modBtn->setIcon(QIcon(":/icon/37.png"));
        }else if(event->type()==QEvent::Leave){
              ui->modBtn->setIcon(QIcon(":/icon/36.png"));
        }
    }else if(obj==ui->modBtn&&playMod==1){
        if(event->type()==QEvent::Enter){
              ui->modBtn->setIcon(QIcon(":/icon/39.png"));
        }else if(event->type()==QEvent::Leave){
              ui->modBtn->setIcon(QIcon(":/icon/38.png"));
        }
    }else if(obj==ui->modBtn&&playMod==2){
        if(event->type()==QEvent::Enter){
              ui->modBtn->setIcon(QIcon(":/icon/41.png"));
        }else if(event->type()==QEvent::Leave){
              ui->modBtn->setIcon(QIcon(":/icon/40.png"));
        }
    }else if(obj==ui->volumeBtn){
        if(event->type()==QEvent::Enter){
              ui->volumeBtn->setIcon(QIcon(":/icon/34.png"));
        }else if(event->type()==QEvent::Leave){
              ui->volumeBtn->setIcon(QIcon(":/icon/33.png"));
        }
    }else if(obj==volumeWidget){
        if(event->type()==QEvent::Leave){
            volumeWidget->hide();
        }
    }else if(obj==ui->playListBtn){
        if(event->type()==QEvent::Enter){
              ui->playListBtn->setIcon(QIcon(":/icon/53.png"));
        }else if(event->type()==QEvent::Leave){
              ui->playListBtn->setIcon(QIcon(":/icon/52.png"));
        }
    }


    return   QObject::eventFilter(obj, event);
}

void lyricWidget::on_nextBtn_clicked()
{
    emit nextRequset();
}

void lyricWidget::on_preBtn_clicked()
{
    emit prevRequest();
}

void lyricWidget::on_modBtn_clicked()
{
    emit modRequest();
}

void lyricWidget::on_volumeBtn_clicked()
{
    emit volumeRequest();
}

void lyricWidget::on_playBtn_clicked()
{
    emit isPlayRequset();
    update();
}

void lyricWidget::update(){
    if(isPlaying){
        ui->playBtn->setIcon(QIcon(":/icon/43.png"));
    }else{
        ui->playBtn->setIcon(QIcon(":/icon/42.png"));
    }
    if(isLoved){
        ui->isLoveBtn->setIcon(QIcon(":/icon/58.png"));
    }else{
        ui->isLoveBtn->setIcon(QIcon(":/icon/love.png"));
    }
}

void lyricWidget::musicSliderPressed(){
    isSeeking=true;
}

void lyricWidget::onPosChanged(int val,QString text){
   ui->musicSlider->setValue(val);
   ui->curTimelabel->setText(text);
}

void lyricWidget::on_playListBtn_clicked()
{
    emit showListRequest();
}

void lyricWidget::on_isLoveBtn_clicked()
{
    emit loveRequest();
    update();
}
