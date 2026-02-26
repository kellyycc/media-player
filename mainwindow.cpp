#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QGraphicsDropShadowEffect>
#include<QtDebug>
#include<QPushButton>
#include<QIcon>
#include<QEvent>
#include<QDir>
#include<QFileInfoList>
#include<QMediaPlayer>
#include<QMediaMetaData>
#include<QPointer>
#include <QStyle>
#include <QAbstractButton>
#include<QFileDialog>
#include<QTimer>
#include<QBuffer>
#include<QFileInfo>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    Player=new mediaPlayer(this);
    songList = new QList<song>;
    curTable=new QTableWidget;
    loveList=new QList<song>;
    recList=new QList<song>;
    fastplaylist=new playList(this);
    fastplaylist->hide();
    fastplaylist->installEventFilter(this);
    volumeWidget=new volume(this);
    volumeWidget->hide();
    volumeWidget->installEventFilter(this);
    lrcWidget = new lyricWidget(this);
    lrcWidget->hide();
    initButtongroup();//初始化按钮组
    initTableWidget();//初始化表
    loadloveListFromJson();//加载我喜欢
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint);
    this->setFixedSize(1310,850);
    setStyle();//优化样式
    connect(ui->minBtn,&QPushButton::clicked,this,&MainWindow::minBtnClicked);//连接最小化按钮
    connect(ui->maxBtn,&QPushButton::clicked,this,&MainWindow::maxbtnClicked);//连接最大化按钮
    connect(ui->closeBtn,&QPushButton::clicked,this,&MainWindow::closeBtnClicked);//连接关闭按钮
    ui->MidstackedWidget->setCurrentIndex(pageIdx);//初始化stackedWidget
    connect(ui->skinBtn,&QPushButton::clicked,this,&MainWindow::themebtnclicked);//连接换肤按钮
    connect(ui->theme1, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);//连接8个换肤按钮
    connect(ui->theme2, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme3, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme4, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme5, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme6, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme7, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme8, &QPushButton::clicked, this, &MainWindow::themeBtnClicked);
    connect(ui->theme9, &QPushButton::clicked, this, &MainWindow::recoverthemeBtnClicked);//这个按钮用于恢复最初的主题
    connect(ui->localBtn,&QPushButton::clicked,this,&MainWindow::localBtnClicked);//连接本地与下载按钮
    connect(ui->local_Page_empty_addBtn,&QPushButton::clicked,this,&MainWindow::addMusicSlots);//连接两个添加按钮
    connect(ui->local_page_addBtn,&QPushButton::clicked,this,&MainWindow::addMusicSlots);
    connect(this,&MainWindow::musicLoadFinished,this,[=](){//数据加载完成
        if(songList->count()!=0){
            syncLoveState();
            addToLocalTableWidget();
            ui->localpage_stackedWidget->setCurrentIndex(0);
        }
    });
    connect(ui->local_tableWidget,&QTableWidget::cellDoubleClicked,this,[=](int row){//双击本地歌单表
        curTable=ui->local_tableWidget;
        curRow=row;
        fastplaylist->setList(curTable);
        onTableCLicked(row);
        fastplaylist->setCurRow(row);
        playSlots();
        initRecList();
        addToRecentTableWidget();
    });
    connect(ui->love_tableWidget,&QTableWidget::cellDoubleClicked,this,[=](int row){//双击我喜欢歌单表
        curTable=ui->love_tableWidget;
        curRow=row;
        fastplaylist->setList(curTable);
        onTableCLicked(row);
        fastplaylist->setCurRow(row);
        playSlots();
        initRecList();
        addToRecentTableWidget();
    });
    connect(ui->recent_tableWidget,&QTableWidget::cellDoubleClicked,this,[=](int row){//双击最近歌单
        curTable=ui->recent_tableWidget;
        curRow=row;
        fastplaylist->setList(curTable);
        onTableCLicked(row);
        fastplaylist->setCurRow(row);
        playSlots();
    });
    connect(ui->isLoveBtn,&QPushButton::clicked,this,&MainWindow::toggleSongLoveFromBouWidget);//连接底部的喜欢按钮
    connect(ui->playListBtn,&QPushButton::clicked,this,&MainWindow::onPlaylistBtnClicked);//连接播放列表按钮
    connect(fastplaylist,&playList::doubleClicked,this,&MainWindow::onPlayListClicked);//播放列表被双击时
    connect(ui->playBtn,&QPushButton::clicked,this,&MainWindow::playSlots);//点击播放按钮
    connect(ui->nextBtn,&QPushButton::clicked,this,&MainWindow::loadNext);//下一首
    connect(ui->preBtn,&QPushButton::clicked,this,&MainWindow::loadPrev);//上一首
    connect(ui->modBtn,&QPushButton::clicked,this,&MainWindow::playModSlots);//播放模式icon更新
    connect(Player,&mediaPlayer::statusChanged,this,&MainWindow::managePlayMod);//播放模式
    connect(ui->musicSlider,&QSlider::sliderPressed,this,&MainWindow::musicSliderPressed);//点击
    connect(ui->musicSlider,&QSlider::sliderReleased,this,&MainWindow::musicSliderRelessed);//释放
    connect(Player,&mediaPlayer::posChanged,this,&MainWindow::onPosChanged);//更新时间显示(自然状态）
    connect(ui->musicSlider,&QSlider::sliderMoved,this,&MainWindow::musicSliderMoved);//更新时间显示（拖动）
    connect(ui->lovePage_playBtn,&QPushButton::clicked,this,&MainWindow::btnPlaySltos_love);//连接播放按钮
    connect(ui->lovePage_clearbtn,&QPushButton::clicked,this,&MainWindow::btnClearSlots_love);
    connect(ui->localPage_playBtn,&QPushButton::clicked,this,&MainWindow::btnPlaySltos_local);
    connect(ui->localPage_clearBtn,&QPushButton::clicked,this,&MainWindow::btnClearSlots_local);//连接清空按钮
    connect(ui->recPage_playbtn,&QPushButton::clicked,this,&MainWindow::btnPlaySltos_recent);
    connect(ui->recPage_clearBtn,&QPushButton::clicked,this,&MainWindow::btnClearSlots_recent);
    connect(ui->volumeBtn,&QPushButton::clicked,this,&MainWindow::onVolumeBtnClicked);//连接声音按钮
    connect(volumeWidget,&volume::moved,this,[=](int val){//改变声音
        Player->setVolume(val);
    });
    connect(volumeWidget,&volume::Mute,this,[=](){//静音
        Player->setVolume(0);
    });
    connect(volumeWidget,&volume::Recover,this,[=](){//恢复声音
        Player->setVolume(volumeWidget->preVolume);
    });
    connect(ui->dirBtn,&QPushButton::clicked,this,[=](){//显示与隐藏歌词界面
        if(lrcWidget->isHidden()){
            lrcWidget->show();
        }else{
            lrcWidget->hide();
        }
    });
    connect(lrcWidget,&lyricWidget::showMin,this,&MainWindow::minBtnClicked);//连接三个按钮
    connect(lrcWidget,&lyricWidget::showMax,this,&MainWindow::maxbtnClicked);
    connect(lrcWidget,&lyricWidget::close,this,&MainWindow::closeBtnClicked);
    connect(Player, &mediaPlayer::posChanged,lrcWidget,&lyricWidget::syncLyrics);//歌词同步滑动
    connect(Player,&mediaPlayer::durationChanged,this,[=](qint64 val){//切歌时同步歌词，歌词文件必须与歌曲同名且同级目录
        if(curRow==-1){
            lrcWidget->isLoved=false;
        }else{
            lrcWidget->isLoved=curTable->item(curRow,1)->data(Qt::UserRole+1).value<bool>();
        }
        QString fil=Player->currentMediaPath();
        QFileInfo info(fil);

        // 去掉后缀
        QString baseName = info.completeBaseName();
        QString pathWithoutSuffix = info.path() + "/" + baseName;

        QString filepath = pathWithoutSuffix+".lrc";
        lrcWidget->durationText=formatTime(Player->duration());
        lrcWidget->titleText = curTable->item(curRow,1)->text() + '-' + curTable->item(curRow,2)->text();
        lrcWidget->init(filepath);
    });
    connect(lrcWidget,&lyricWidget::coverArtRequest,this,[=](){//传输图片
        lrcWidget->pix=curTable->item(curRow,1)->data(Qt::UserRole+2).value<QPixmap>();
    });
    connect(lrcWidget,&lyricWidget::nextRequset,this,&MainWindow::loadNext);//加载歌词界面下一首
    connect(lrcWidget,&lyricWidget::prevRequest,this,&MainWindow::loadPrev);//加载歌词界面上一首
    connect(lrcWidget,&lyricWidget::modRequest,this,&MainWindow::playModSlots);//歌词界面播放模式切换
    connect(lrcWidget,&lyricWidget::volumeRequest,this,[=](){//歌词界面声音显示
        isfromLrc=true;//标记，方便后面移动到正确位置
        volumeWidget->raise();
        onVolumeBtnClicked();
        isfromLrc=false;//取消标记
    });
    connect(Player, &mediaPlayer::stateChanged, this, [=](QMediaPlayer::State state){//更新歌词界面播放按钮icon
        if(state == QMediaPlayer::PlayingState){
            lrcWidget->isPlaying = true;
            ui->playBtn->setIcon(QIcon(":/icon/43.png"));
        } else if(state == QMediaPlayer::PausedState){
            lrcWidget->isPlaying = false;
            ui->playBtn->setIcon(QIcon(":/icon/42.png"));
        }else{
            return;
        }
        lrcWidget->update();
    });
    connect(lrcWidget,&lyricWidget::isPlayRequset,this,[=](){//歌词界面处理播放按钮
        playSlots();
    });
    connect(lrcWidget,&lyricWidget::sliderRelessed,this,[=](int val){//歌词界面滑动slider
        ui->musicSlider->setValue(val);
        int pos=(val*Player->duration())/100;
        Player->setPosition(pos);
        lrcWidget->isSeeking=false;
        Player->play();
        ui->playBtn->setIcon(QIcon(":/icon/43.png"));
    });
    connect(Player,&mediaPlayer::posChanged,this,[=](int val){//歌词界面slider自然滑动
        if(!this->isSeeking&&Player->duration()>0){
            int process=(val * 100)/Player->duration();
            lrcWidget->onPosChanged(process,formatTime(val));
        }
    });
    connect(lrcWidget,&lyricWidget::sliderMoved,this,[=](int value){//歌词界面滑动中同步label显示
        int pos = (value * Player->duration()) / 100;
        lrcWidget->text=formatTime(pos);
    });
    connect(lrcWidget,&lyricWidget::showListRequest,this,[=](){//处理歌词界面播放列表按钮
        fastplaylist->raise();
        onPlaylistBtnClicked();
    });
    connect(lrcWidget,&lyricWidget::loveRequest,this,[=](){//处理歌词界面我喜欢按钮
        bool newState=!curTable->item(curRow,1)->data(Qt::UserRole+1).value<bool>();
        lrcWidget->isLoved=newState;
        toggleSongLoveFromBouWidget();
    });
}
MainWindow::~MainWindow()
{
    saveloveListToJson();
    delete ui;
}

void MainWindow::setStyle(){
    //样式表优化
   set_background_Qss();

   ui->leftBtn->setStyleSheet("QPushButton{border-image:url(:/icon/1.png);}"
                             "QPushButton:hover{border-image:url(:/icon/2.png);}"
                              );
   ui->rightBtn->setStyleSheet("QPushButton{border-image:url(:/icon/rig1.png);}"
                               "QPushButton:hover{border-image:url(:/icon/rig2.png);}");
   ui->minBtn->setStyleSheet("QPushButton{border-image:url(:/icon/3.png);}"
                             "QPushButton:hover{border-image:url(:/icon/4.png);}");
   ui->maxBtn->setStyleSheet("QPushButton{border-image:url(:/icon/5.png);}"
                             "QPushButton:hover{border-image:url(:/icon/6.png);}");
   ui->closeBtn->setStyleSheet("QPushButton{border-image:url(:/icon/9.png);}"
                               "QPushButton:hover{border-image:url(:/icon/10.png);}");
   ui->homeBtn->setIcon(QIcon(":/icon/11.png"));
   ui->home2Btn->setIcon(QIcon(":/icon/13.png"));
   ui->homeBtn->installEventFilter(this);//部分按钮因为图标大小的问题这里hover用事件过滤器处理
   ui->home2Btn->installEventFilter(this);
   connect(ui->homeBtn, &QPushButton::toggled, this, [=](bool checked){
       if(checked) {
           ui->homeBtn->setIcon(QIcon(":/icon/12.png")); // 选中状态图标
       } else {
           ui->homeBtn->setIcon(QIcon(":/icon/11.png")); // 未选中状态图标
       }
   });
   connect(ui->home2Btn, &QPushButton::toggled, this, [=](bool checked){
       if(checked) {
           ui->home2Btn->setIcon(QIcon(":/icon/14.png")); // 选中状态图标
       } else {
           ui->home2Btn->setIcon(QIcon(":/icon/13.png")); // 未选中状态图标
       }
   });
   ui->lovebtn->setIcon(QIcon(":/icon/love-left.png"));
   ui->updataBtn->installEventFilter(this);
   ui->updataBtn->setIcon(QIcon(":/icon/refresh.png"));
   ui->recentBtn->setIcon(QIcon(":/icon/recent-left.png"));
   ui->localBtn->setIcon(QIcon(":/icon/local-left.png"));
   ui->listenListbtn->setIcon(QIcon(":/icon/list-left.png"));
   const QString buttonStyle =
               "QPushButton {"
               "    border-radius: 10px;"
               "    border: none;"
               "    text-align: left;"
               "}"
               "QPushButton:hover {"
               "    background-color:rgb(230, 230, 230);"
               "}"
               "QPushButton:checked {"
               "    background-color:rgb(220, 220, 220);"
               "}";

    ui->lovebtn->setStyleSheet(buttonStyle);
    ui->recentBtn->setStyleSheet(buttonStyle);
    ui->localBtn->setStyleSheet(buttonStyle);
    ui->listenListbtn->setStyleSheet(buttonStyle);

   ui->settingBtn->setIcon(QIcon(":/icon/95.png"));
   ui->skinBtn->setIcon(QIcon(":/icon/93.png"));
   ui->gamebtn->setIcon(QIcon(":/icon/97.png"));
   ui->settingBtn->installEventFilter(this);//这里三个按钮同理，因为图标大小原因就不用QSS处理了
   ui->skinBtn->installEventFilter(this);
   ui->gamebtn->installEventFilter(this);
   ui->isLoveBtn->setIcon(QIcon(":/icon/love.png"));
   ui->commentBtn->setIcon(QIcon(":/icon/comment.png"));
   ui->morebtn->setIcon(QIcon(":/icon/more.png"));

   ui->modBtn->setIcon(QIcon(":/icon/36.png"));//qss太模糊,这里开始统一用icon和过滤器处理
   ui->modBtn->installEventFilter(this);
   ui->preBtn->setIcon(QIcon(":/icon/44.png"));
   ui->preBtn->installEventFilter(this);
   ui->playBtn->setIcon(QIcon(":/icon/42.png"));
   ui->nextBtn->setIcon(QIcon(":/icon/46.png"));
   ui->nextBtn->installEventFilter(this);
   ui->volumeBtn->setIcon(QIcon(":/icon/33.png"));
   ui->volumeBtn->installEventFilter(this);

   ui->dirBtn->setIcon(QIcon(":/icon/31.png"));
   ui->dirBtn->installEventFilter(this);
   ui->playListBtn->setIcon(QIcon(":/icon/52.png"));
   ui->playListBtn->installEventFilter(this);

   initButtons(ui->leftBtn);
   initButtons(ui->rightBtn);
   initButtons(ui->minBtn);
   initButtons(ui->maxBtn);
   initButtons(ui->closeBtn);
   initButtons(ui->updataBtn);

   ui->theme1->setIcon(QIcon(":/icon/105.png"));
   ui->theme2->setIcon(QIcon(":/icon/99.png"));
   ui->theme3->setIcon(QIcon(":/icon/100.png"));
   ui->theme4->setIcon(QIcon(":/icon/101.png"));
   ui->theme5->setIcon(QIcon(":/icon/102.png"));
   ui->theme6->setIcon(QIcon(":/icon/103.png"));
   ui->theme7->setIcon(QIcon(":/icon/104.png"));
   ui->theme8->setIcon(QIcon(":/icon/106.png"));
   ui->theme9->setIcon(QIcon(":/icon/111.png"));

   centralWidgetStyle = ui->centralwidget->styleSheet();//记录styleSheet方便后面恢复
   leftWidgetStyle = ui->LeftWidget->styleSheet();
   topWidgetStyle = ui->TopWidget->styleSheet();
   bouWidgetStyle = ui->BouWidget->styleSheet();

   ui->localPage_localmusic->setStyleSheet(
               R"(
                       QPushButton{
                           color: black;
                           background-color: transparent;
                           border: none;
                           text-decoration: none;
                           border-radius:10px;
                           font: 10pt "Microsoft YaHei UI";
                       }
                       QPushButton:hover {
                           color:rgb(0, 255, 0);
                           background-color: transparent;
                           text-decoration: none;
                       }
                       QPushButton:checked {
                       color:rgb(0, 255, 0);
                       background-color: transparent;
                        }
                   )"
               );
   ui->localPage_downloadmusic->setStyleSheet(
               R"(
                       QPushButton{
                           color: black;
                           background-color: transparent;
                           border: none;
                           border-radius:10px;
                           font: 10pt "Microsoft YaHei UI";
                       }
                       QPushButton:hover {
                           color:rgb(0, 255, 0);
                           background-color: transparent;
                       }
                       QPushButton:checked {
                       color:rgb(0, 255, 0);
                       background-color: transparent;
                       }
                   )"
               );


}

void MainWindow::set_background_Qss(){
    //背景样式优化
    setAttribute(Qt::WA_TranslucentBackground);
       setStyleSheet(
           "QMainWindow { background: transparent; }"
           "#centralwidget { "
           "background-color:rgb(240, 240, 240); "
           "border-radius: 10px; "
           "}"
       );

       // 添加阴影（作用于 centralwidget）
     /*
       QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
       shadow->setBlurRadius(15);
       shadow->setOffset(0, 0);
       shadow->setColor(QColor(0, 0, 0, 100));
       ui->centralwidget->setGraphicsEffect(shadow);*/
}

void MainWindow::initButtons(QPushButton*btn){
    //适应大小
   btn->setFixedSize(22,22);
   btn->setIconSize(btn->size());
}

void MainWindow::minBtnClicked(){
    //处理最小化
    this->showMinimized();
}
void MainWindow::maxbtnClicked(){
    //处理最大化
   if(this->isMaximized()){
       this->showNormal();
        //最小化时还原某些控件大小
       ui->SearchLineEdit->setMinimumWidth(250);
       ui->musicSlider->setMinimumWidth(230);
   }else{
       this->showMaximized();
       //最大化时改变某些控件大小
       ui->SearchLineEdit->setMinimumWidth(400);
       ui->musicSlider->setMinimumWidth(550);
   }
   if (lrcWidget->parent() == this) {
           lrcWidget->setGeometry(this->rect());
       }
}
void MainWindow::closeBtnClicked(){
    //处理关闭
    close();
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event){
    //事件过滤器
    //处理两种状态下图标改变
    if(watched==ui->homeBtn){
        if(event->type()==QEvent::Enter&&!ui->homeBtn->isChecked()){
             ui->homeBtn->setIcon(QIcon(":/icon/12.png"));
        }else if(event->type()==QEvent::Leave&&!ui->homeBtn->isChecked()){
             ui->homeBtn->setIcon(QIcon(":/icon/11.png"));
        }
    }else if(watched==ui->home2Btn){
        if(event->type()==QEvent::Enter&&!ui->home2Btn->isChecked()){
             ui->home2Btn->setIcon(QIcon(":/icon/14.png"));
        }else if(event->type()==QEvent::Leave&&!ui->home2Btn->isChecked()){
             ui->home2Btn->setIcon(QIcon(":/icon/13.png"));
        }
    }else if(watched==ui->settingBtn){
        if(event->type()==QEvent::Enter){
             ui->settingBtn->setIcon(QIcon(":/icon/96.png"));
        }else if(event->type()==QEvent::Leave){
             ui->settingBtn->setIcon(QIcon(":/icon/95.png"));
        }
    }else if(watched==ui->skinBtn){
        if(event->type()==QEvent::Enter){
              ui->skinBtn->setIcon(QIcon(":/icon/94.png"));
        }else if(event->type()==QEvent::Leave){
              ui->skinBtn->setIcon(QIcon(":/icon/93.png"));
        }
    }else if(watched==ui->gamebtn){
        if(event->type()==QEvent::Enter){
              ui->gamebtn->setIcon(QIcon(":/icon/98.png"));
        }else if(event->type()==QEvent::Leave){
              ui->gamebtn->setIcon(QIcon(":/icon/97.png"));
        }
    }else if(watched==ui->updataBtn){
        if(event->type()==QEvent::Enter){
              ui->updataBtn->setIcon(QIcon(":/icon/refresh2.png"));
        }else if(event->type()==QEvent::Leave){
              ui->updataBtn->setIcon(QIcon(":/icon/refresh.png"));
        }
    }else if(watched==ui->modBtn&&playMod==0){
        if(event->type()==QEvent::Enter){
              ui->modBtn->setIcon(QIcon(":/icon/37.png"));
        }else if(event->type()==QEvent::Leave){
              ui->modBtn->setIcon(QIcon(":/icon/36.png"));
        }
    }else if(watched==ui->modBtn&&playMod==1){
        if(event->type()==QEvent::Enter){
              ui->modBtn->setIcon(QIcon(":/icon/39.png"));
        }else if(event->type()==QEvent::Leave){
              ui->modBtn->setIcon(QIcon(":/icon/38.png"));
        }
    }else if(watched==ui->modBtn&&playMod==2){
        if(event->type()==QEvent::Enter){
              ui->modBtn->setIcon(QIcon(":/icon/41.png"));
        }else if(event->type()==QEvent::Leave){
              ui->modBtn->setIcon(QIcon(":/icon/40.png"));
        }
    }else if(watched==ui->preBtn){
        if(event->type()==QEvent::Enter){
              ui->preBtn->setIcon(QIcon(":/icon/45.png"));
        }else if(event->type()==QEvent::Leave){
              ui->preBtn->setIcon(QIcon(":/icon/44.png"));
        }
    }else if(watched==ui->nextBtn){
        if(event->type()==QEvent::Enter){
              ui->nextBtn->setIcon(QIcon(":/icon/47.png"));
        }else if(event->type()==QEvent::Leave){
              ui->nextBtn->setIcon(QIcon(":/icon/46.png"));
        }
    }else if(watched==ui->volumeBtn){
        if(event->type()==QEvent::Enter){
              ui->volumeBtn->setIcon(QIcon(":/icon/34.png"));
        }else if(event->type()==QEvent::Leave){
              ui->volumeBtn->setIcon(QIcon(":/icon/33.png"));
        }
    }else if(watched==ui->dirBtn){
        if(event->type()==QEvent::Enter){
              ui->dirBtn->setIcon(QIcon(":/icon/32.png"));
        }else if(event->type()==QEvent::Leave){
              ui->dirBtn->setIcon(QIcon(":/icon/31.png"));
        }
    }else if(watched==ui->playListBtn){
        if(event->type()==QEvent::Enter){
              ui->playListBtn->setIcon(QIcon(":/icon/53.png"));
        }else if(event->type()==QEvent::Leave){
              ui->playListBtn->setIcon(QIcon(":/icon/52.png"));
        }
    }else if(watched==volumeWidget){
        if(event->type()==QEvent::Leave){
            volumeWidget->hide();
        }
    }else if(watched==fastplaylist){
        if(event->type()==QEvent::Leave){
            fastplaylist->hide();
        }
    }

     return QObject::eventFilter(watched, event);
}

void MainWindow::themebtnclicked(){
    this->pageIdx=SKIN_PAGE;
    changePage();
}

void MainWindow::dotheme(const QString path){
    ui->centralwidget->setStyleSheet(
        QString("QWidget#centralwidget { "
                "background-image: url(%1);"
                "background-position: center;"
                "border-radius: 15px; }").arg(path)
    );
    ui->LeftWidget->setStyleSheet("background: transparent;");
    ui->TopWidget->setStyleSheet("background: transparent;");
    ui->BouWidget->setStyleSheet("background: transparent;");
    ui->MidstackedWidget->setStyleSheet("background: transparent;");
    ui->homeBtn->setStyleSheet("background: transparent;");
    ui->home2Btn->setStyleSheet("background: transparent;");
    for(int i = 0; i < ui->MidstackedWidget->count(); ++i){
        QWidget *page = ui->MidstackedWidget->widget(i);
        page->setStyleSheet("background: transparent;");
    }
}
void MainWindow:: changePage(){
    ui->MidstackedWidget->setCurrentIndex(this->pageIdx);
}

void MainWindow::themeBtnClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    if(btn == ui->theme1){
        dotheme(":/icon/105.png");
    } else if(btn == ui->theme2){
        dotheme(":/icon/99.png");
    } else if(btn == ui->theme3){
        dotheme(":/icon/100.png");
    }else if(btn == ui->theme4){
        dotheme(":/icon/101.png");
    }else if(btn == ui->theme5){
        dotheme(":/icon/102.png");
    }else if(btn == ui->theme6){
        dotheme(":/icon/103.png");
    }else if(btn == ui->theme7){
        dotheme(":/icon/104.png");
    }else if(btn == ui->theme8){
        dotheme(":/icon/106.png");
    }

}

void MainWindow::recoverthemeBtnClicked(){
    ui->centralwidget->setStyleSheet(centralWidgetStyle);
    ui->LeftWidget->setStyleSheet(leftWidgetStyle);
    ui->TopWidget->setStyleSheet(topWidgetStyle);
    ui->BouWidget->setStyleSheet(bouWidgetStyle);

    // stackedWidget 页面恢复默认
    ui->MidstackedWidget->setStyleSheet("");
    for(int i = 0; i < ui->MidstackedWidget->count(); ++i){
        QWidget *page = ui->MidstackedWidget->widget(i);
        page->setStyleSheet(
            "background-color:rgb(250, 250, 250);;"
            "border-bottom-left-radius: 15px;"
            "border-bottom-right-radius: 15px;"
        );
    }

    // 恢复按钮背景
    ui->homeBtn->setStyleSheet(
        "QPushButton {"
        "   border-radius: 10px;"
        "   font: 10pt \"Microsoft YaHei UI\";"
        "   background-color: rgb(231, 231, 231);"
        "}"
    );
    ui->home2Btn->setStyleSheet(
        "QPushButton {"
        "   border-radius: 10px;"
        "   font: 10pt \"Microsoft YaHei UI\";"
        "   background-color: rgb(231, 231, 231);"
        "}"
    );
}

void MainWindow::localBtnClicked(){
    this->pageIdx=LOCAL_PAGE;
    this->changePage();
}

void MainWindow::loadLocalMusic(const QString filePath)
{

    QFileInfo fileInfo(filePath);
       if (!fileInfo.exists() || !fileInfo.isFile()) {
           qDebug() << "文件不存在:" << filePath;
           return;
       }

       // 检查文件格式
       QString suffix = fileInfo.suffix().toLower();
       QStringList supportedFormats = {"mp3", "wav", "flac", "m4a"};
       if (!supportedFormats.contains(suffix)) {
           qDebug() << "不支持的音频格式:" << filePath;
           return;
       }

       auto player = new QMediaPlayer(this);
       QSharedPointer<std::function<void()>> loadNext(new std::function<void()>);

       *loadNext = [=]() mutable {
           song tempSong;
           tempSong.filepath = filePath;

           disconnect(player, nullptr, nullptr, nullptr);
           player->setMedia(QUrl::fromLocalFile(tempSong.filepath));

           // 开始加载元数据
           player->play();
           player->pause();

           connect(player,&QMediaPlayer::metaDataAvailableChanged, player,
                   [=](bool available) mutable {
                       if (!available) return;

                       tempSong.title  = player->metaData(QMediaMetaData::Title).toString();
                       tempSong.artist = player->metaData(QMediaMetaData::Author).toString();
                       tempSong.album  = player->metaData(QMediaMetaData::AlbumTitle).toString();
                       tempSong.duration = player->duration();

                       if (tempSong.title.isEmpty())
                           tempSong.title = fileInfo.baseName();
                       if (tempSong.artist.isEmpty())
                           tempSong.artist = "未知歌手";

                       QVariant cover = player->metaData(QMediaMetaData::ThumbnailImage);
                       if (cover.isValid()) {
                           QImage img = cover.value<QImage>();
                           if (!img.isNull())
                               tempSong.coverart = QPixmap::fromImage(img);
                       } else {
                               tempSong.coverart = QPixmap(":/icon/defaultImage.png");
                       }
                       if(!songList->contains(tempSong))//这里要重载运算符
                       songList->append(tempSong);
                       qDebug() << "已加载:" << tempSong.title;

                       // 发送加载完成信号
                       emit musicLoadFinished();
                       player->stop();
                       player->deleteLater();

                       });

       };

       (*loadNext)();
}


void MainWindow::initButtongroup(){
    buttonGroup=new QButtonGroup(this);
    buttonGroup->setExclusive(true); // 设置为互斥模式
    QList<QPushButton*> buttons;
    buttons << ui->localPage_localmusic << ui->localPage_downloadmusic;
    for (QPushButton *button : buttons) {
         // 设置按钮为可选中
         button->setCheckable(true);
         buttonGroup->addButton(button);
     }
    connect(buttonGroup, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),
                this, &MainWindow::ButtonGroupClicked);

       // 设置默认选中的按钮
       ui->localPage_localmusic->setChecked(true);
       ui->localpage_stackedWidget->setCurrentIndex(1);

     buttonGroup2=new QButtonGroup(this);
     buttonGroup2->setExclusive(true);
     QList<QPushButton*> buttons2;
     buttons2 << ui->homeBtn << ui->home2Btn << ui->lovebtn << ui->localBtn <<ui->listenListbtn
              << ui->recentBtn << ui->skinBtn << ui->settingBtn;
     for (QPushButton *button : buttons2) {
          // 设置按钮为可选中
          button->setCheckable(true);
          buttonGroup2->addButton(button);
      }
     connect(buttonGroup2, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),
                 this, &MainWindow::ButtonGroupClicked);
     ui->localBtn->setChecked(true);
     ui->MidstackedWidget->setCurrentIndex(LOCAL_PAGE);
}

void MainWindow::ButtonGroupClicked(QAbstractButton *button)
{
    QPushButton *clickedButton = qobject_cast<QPushButton*>(button);
        if (!clickedButton) return;

        // 处理页面切换逻辑
        if (clickedButton == ui->localPage_localmusic&&ui->local_tableWidget->rowCount()==0) {
            ui->localpage_stackedWidget->setCurrentIndex(1);
        }else if(clickedButton == ui->localPage_localmusic&&ui->local_tableWidget->rowCount()!=0){
            ui->localpage_stackedWidget->setCurrentIndex(0);
        }else if (clickedButton == ui->localPage_downloadmusic) {
            ui->localpage_stackedWidget->setCurrentIndex(2);
        }

        if(clickedButton==ui->homeBtn){
            ui->MidstackedWidget->setCurrentIndex(HOME1_PAGE);
            ui->homeBtn->setChecked(true);
        }else if(clickedButton==ui->home2Btn){
            ui->MidstackedWidget->setCurrentIndex(HOME2_PAGE);
            ui->home2Btn->setChecked(true);
        }else if(clickedButton==ui->lovebtn){
            ui->MidstackedWidget->setCurrentIndex(LOVE_PAGE);
            ui->lovebtn->setChecked(true);
        }else if(clickedButton==ui->localBtn){
            ui->MidstackedWidget->setCurrentIndex(LOCAL_PAGE);
            ui->localBtn->setChecked(true);
        }else if(clickedButton==ui->recentBtn){
            ui->MidstackedWidget->setCurrentIndex(RECENT_PAGE);
            ui->recentBtn->setChecked(true);
        }else if(clickedButton==ui->listenListbtn){
            ui->MidstackedWidget->setCurrentIndex(LISTENLIST_PAGE);
            ui->listenListbtn->setChecked(true);
        }else if(clickedButton==ui->skinBtn){
            ui->MidstackedWidget->setCurrentIndex(SKIN_PAGE);
            ui->skinBtn->setChecked(true);
        }else if(clickedButton==ui->settingBtn){
            ui->MidstackedWidget->setCurrentIndex(SETTING_PAGE);
            ui->settingBtn->setChecked(true);
        }


}

void MainWindow::addMusicSlots(){
    QStringList filePaths = QFileDialog::getOpenFileNames(this,"选择音频文件",QDir::homePath(),
    "media (*.mp3 *.wav *.flac *.m4a);;所有文件 (*.*)"
    );

    if(filePaths.isEmpty()) return;  // 用户取消选择文件

    // 逐个加载选中的文件
    for(const QString &filePath : filePaths) {
        loadLocalMusic(filePath);
    }

}
void MainWindow::addToLocalTableWidget(){
    if(!songList || songList->count() == 0) {
        qDebug() << "歌曲列表为空";
        return;
    }

    ui->local_tableWidget->setRowCount(0);

    for(int i = 0; i < songList->count(); ++i){
        const song &element = (*songList)[i]; // 使用常量引用
        int row = ui->local_tableWidget->rowCount();
        ui->local_tableWidget->insertRow(row);

        //封面
        QLabel* coverLabel = new QLabel();
        coverLabel->setFixedSize(48,48);
        coverLabel->setPixmap(element.coverart.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        coverLabel->setAlignment(Qt::AlignCenter);

        // 歌曲名
        QTableWidgetItem* title = new QTableWidgetItem(element.title);
        title->setData(Qt::UserRole, element.filepath); // 存储文件路径
        title->setData(Qt::UserRole + 1, element.isloved);//存储是否被喜欢
        title->setData(Qt::UserRole+2,element.coverart);//存储图片
        title->setData(Qt::UserRole+3,element.duration);// 时长
        // 歌手
        QTableWidgetItem *artist = new QTableWidgetItem(element.artist);

        // 喜欢按钮
        QPushButton *islovedButton = new QPushButton(this);
        islovedButton->setFixedSize(30, 30);

        // 设置初始图标
        if(element.isloved){
            islovedButton->setIcon(QIcon(":/icon/58.png"));
        } else {
            islovedButton->setIcon(QIcon(":/icon/love.png"));
        }
        islovedButton->setIconSize(QSize(25, 25));
        islovedButton->setStyleSheet(
            "QPushButton {"
            "    border: none;"
            "    background: transparent;"
            "    border-radius: 2px;"
            "}");

        // 连接喜欢按钮信号 - 使用索引
        connect(islovedButton, &QPushButton::clicked, this, [this, i, islovedButton, title]() {
            toggleSongLove(i, islovedButton, title,false);
        });

        // 专辑
        QTableWidgetItem *album = new QTableWidgetItem(element.album);

        // 时长
        QString durationText = formatTime(element.duration);
        QTableWidgetItem *duration = new QTableWidgetItem(durationText);
        duration->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        // 设置到表格
        ui->local_tableWidget->setCellWidget(row,0,coverLabel);
        ui->local_tableWidget->setItem(row, 1, title);
        ui->local_tableWidget->setItem(row, 2, artist);
        ui->local_tableWidget->setCellWidget(row, 3, islovedButton);
        ui->local_tableWidget->setItem(row, 4, album);
        ui->local_tableWidget->setItem(row, 5, duration);
    }

    qDebug() << "成功添加" << songList->count() << "首歌曲到本地表格";
}
void MainWindow::setupMusicTable(QTableWidget *tableWidget) {

    // 设置列数
    tableWidget->setColumnCount(6); //封面、歌曲名、歌手、操作、专辑、时长

    // 设置列宽
    tableWidget->setColumnWidth(0,70);     //封面
    tableWidget->setColumnWidth(1, 300);   //歌曲名
    tableWidget->setColumnWidth(2, 150);   // 歌手
    tableWidget->setColumnWidth(3, 50);  // 操作
    tableWidget->setColumnWidth(4, 200);  // 专辑
    tableWidget->setColumnWidth(5, 80);   // 时长

    // 表格属性设置
    tableWidget->setShowGrid(false);              // 不显示网格线
    tableWidget->setAlternatingRowColors(true);   // 交替行颜色
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows); // 整行选择
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection); // 单行选择
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);   // 不可编辑
    tableWidget->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel); // 平滑滚动
    tableWidget->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);//左对齐
    tableWidget->setAutoScroll(false);//禁用自动滚动
    // 设置行高
    tableWidget->verticalHeader()->setDefaultSectionSize(70);
    tableWidget->verticalHeader()->setVisible(false); // 隐藏垂直表头
    tableWidget->setFocusPolicy(Qt::NoFocus);//取消焦点
    tableWidget->setStyleSheet(
        "QTableWidget {"
        "    background-color:transparent;"
        "    border:none;"
        "}"
        "QTableWidget::item {"
        "    background-color: rgb(245, 245, 245);"    // 偶数行颜色
        "    border-bottom: 1px solid #e0e0e0;"
        "    padding: 8px;"
        "}"
        "QTableWidget::item:alternate {"
        "    background-color:rgb(250, 250, 250);"  // 奇数行颜色
        "}"
        "QTableWidget::item:first {"
        "    border-top-left-radius: 8px;"
        "    border-bottom-left-radius: 8px;"
        "}"
        "QTableWidget::item:last {"
        "    border-top-right-radius: 8px;"
        "    border-bottom-right-radius: 8px;"
        "}"
        "QTableWidget::item:selected {"
        "    background-color:rgb(235, 235, 235);"  // 选中行颜色
        "    color: black;"
        "}"
        "QScrollBar:vertical {"
            "    width: 8px;"                           // 滚轮宽度
            "    background: transparent;"              // 背景透明
            "    margin: 0px;"
            "    border-radius: 4px;"
            "}"
            "QScrollBar::handle:vertical {"
            "    background: rgb(230, 230, 230);"       // 滑块浅灰色
            "    min-height: 15px;"
            "    border-radius: 4px;"
            "}"
            "QScrollBar::handle:vertical:hover {"
            "    background: rgb(200, 200, 200);;"       // 滑块悬停颜色
            "}"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
            "    height: 0px;"                           // 去掉上下箭头
            "}"
            "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {"
            "    background: none;"
            "}"
    );
}

void MainWindow::setupTableHeader(QTableWidget *tableWidget) {
    // 设置表头标签
    QStringList headers;
    headers <<""<< "歌曲名" << "歌手" << ""<< "专辑" << "时长";
    tableWidget->setHorizontalHeaderLabels(headers);

    // 设置表头样式
    tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "    background-color:rgb(250, 250, 250);"
        "    padding: 8px;"
        "    border: none;"
        "    border-bottom: 1px solid #e0e0e0;"
        "    font: 14px 'Microsoft YaHei';"
        "    color: #666;"
        "}"
    );

    // 表头拉伸模式
    tableWidget->horizontalHeader()->setStretchLastSection(false);
    tableWidget->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch); // 歌曲名列自动拉伸
}

void MainWindow::initTableWidget(){
    setupMusicTable(ui->local_tableWidget);
    setupTableHeader(ui->local_tableWidget);
    setupMusicTable(ui->love_tableWidget);
    setupTableHeader(ui->love_tableWidget);
    setupMusicTable(ui->recent_tableWidget);
    setupTableHeader(ui->recent_tableWidget);
}
QString MainWindow::formatTime(int time){
    if(time<=0){
        return QString("00:00");
    }
        int tim=time/1000;
        int min=tim/60;
        int sec=tim%60;
        return QString("%1:%2")
                .arg(min, 2, 10, QLatin1Char('0'))
                .arg(sec, 2, 10, QLatin1Char('0'));
    }

void MainWindow::toggleSongLove(int songIndex, QPushButton *button, QTableWidgetItem *title, bool fromLove)
{
    if (!songList || songIndex < 0) return;

    song *target = nullptr;

    // 如果是从“我喜欢”表点击
    if (fromLove) {
        if (songIndex >= loveList->count()) return;
        song &loveSong = (*loveList)[songIndex];
        target = &loveSong;

        // 同时在 songList 中找到对应歌曲（按 filepath 匹配）
        for (song &s : *songList) {
            if (s.filepath == loveSong.filepath) {
                s.isloved = false;
                break;
            }
        }

        // 从 loveList 删除
        loveList->removeAt(songIndex);

        // 更新按钮图标
        button->setIcon(QIcon(":/icon/love.png"));
    }
    else {
        // 从“本地表”点击
        if (songIndex >= songList->count()) return;
        song &s = (*songList)[songIndex];
        target = &s;
        bool newLoveState = !s.isloved;
        s.isloved = newLoveState;
        title->setData(Qt::UserRole + 1, newLoveState);
        for(auto &ele:*recList){//同步到最近表，防止图标不同步
            if(ele==s){
                ele.isloved=s.isloved;
                break;
            }
        }
        if (s.isloved) {
            button->setIcon(QIcon(":/icon/58.png"));
            if (!loveList->contains(s))
                loveList->append(s);
        }
        else {
            button->setIcon(QIcon(":/icon/love.png"));
            loveList->removeAll(s);
        }
    }
    refreshTable();  // 刷新
}

void MainWindow::refreshTable(){
    addToLocalTableWidget();
    addToLoveTableWidget();
    addToRecentTableWidget();
    onTableCLicked(curRow);
}
void MainWindow::onTableCLicked(int row){
    if (!curTable) return;

    if (curTable->rowCount() == 0) {
        curRow = -1;
    }

    if (curRow == -1) {
        QString Tex ="QQ音乐 听你想听";
        ui->musicNamelabel->setText(Tex);
        ui->durLabel->setText("00:00");
        ui->curTimelabel->setText("00:00");
        ui->musicSlider->setValue(0);
        ui->coverArtLabel->setPixmap(QPixmap(":/icon/defaultImage.png").
        scaled(60, 60, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        ui->isLoveBtn->setIcon(QIcon(":/icon/love.png"));
        Player->pause();
        ui->playBtn->setIcon(QIcon(":/icon/42.png"));
        return;
    }

    auto safeItem = [&](int r, int c)->QTableWidgetItem* {
        QTableWidgetItem *it = curTable->item(r, c);
        if (!it) {
            qDebug() << "onTableCLicked: NULL item at row" << r << "col" << c;
        }
        return it;
    };

    QTableWidgetItem *nameItem = safeItem(row, 1);
    QTableWidgetItem *artistItem = safeItem(row, 2);
    QTableWidgetItem *durationItem = safeItem(row, 5);

    // 如果关键 item 缺失，不能继续访问
    if (!nameItem || !artistItem || !durationItem) {
        qDebug() << "onTableCLicked aborted due to null item";
        return;
    }

    //封面 歌曲名 歌手 操作 专辑 时长
    QString Tex = nameItem->text() + '-' + artistItem->text();
    ui->musicNamelabel->setText(Tex);
    ui->durLabel->setText(durationItem->text());

    ui->curTimelabel->setText("00:00");
    ui->musicSlider->setValue(0);

    // 取封面
    QPixmap originalPixmap = nameItem->data(Qt::UserRole+2).value<QPixmap>();
    QPixmap scaledPixmap = originalPixmap.scaled(60, 60, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    ui->coverArtLabel->setPixmap(scaledPixmap);

    // 更新喜欢图标
    bool loved = nameItem->data(Qt::UserRole+1).toBool();
    ui->isLoveBtn->setIcon(QIcon(loved ? ":/icon/58.png" : ":/icon/love.png"));
}

void MainWindow::addToLoveTableWidget(){

     ui->love_tableWidget->setRowCount(0);
    if(!loveList ||loveList->count() == 0) {
        return;  
    }

    for(int i = 0; i < loveList->count(); ++i){
        const song &element = (*loveList)[i]; // 使用常量引用
        int row = ui->love_tableWidget->rowCount();
        ui->love_tableWidget->insertRow(row);

        //封面
        QLabel* coverLabel = new QLabel();
        coverLabel->setFixedSize(48,48);
        coverLabel->setPixmap(element.coverart.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        coverLabel->setAlignment(Qt::AlignCenter);

        // 歌曲名
        QTableWidgetItem* title = new QTableWidgetItem(element.title);
        title->setData(Qt::UserRole, element.filepath); // 存储文件路径
        title->setData(Qt::UserRole + 1, element.isloved);//存储是否被喜欢
        title->setData(Qt::UserRole+2,element.coverart);//存储图片
        title->setData(Qt::UserRole+3,element.duration);// 时长
        // 歌手
        QTableWidgetItem *artist = new QTableWidgetItem(element.artist);

        // 喜欢按钮
        QPushButton *islovedButton = new QPushButton(this);
        islovedButton->setFixedSize(30, 30);

        // 设置初始图标
        if(element.isloved){
            islovedButton->setIcon(QIcon(":/icon/58.png"));
        } else {
            islovedButton->setIcon(QIcon(":/icon/love.png"));
        }
        islovedButton->setIconSize(QSize(25, 25));
        islovedButton->setStyleSheet(
            "QPushButton {"
            "    border: none;"
            "    background: transparent;"
            "    border-radius: 2px;"
            "}");

        // 连接喜欢按钮信号 - 使用索引
        connect(islovedButton, &QPushButton::clicked, this, [this, i, islovedButton, title]() {
           toggleSongLove(i, islovedButton, title,true);
        });

        // 专辑
        QTableWidgetItem *album = new QTableWidgetItem(element.album);

        // 时长
        QString durationText = formatTime(element.duration);
        QTableWidgetItem *duration = new QTableWidgetItem(durationText);
        duration->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        // 设置到表格
        ui->love_tableWidget->setCellWidget(row,0,coverLabel);
        ui->love_tableWidget->setItem(row, 1, title);
        ui->love_tableWidget->setItem(row, 2, artist);
        ui->love_tableWidget->setCellWidget(row, 3, islovedButton);
        ui->love_tableWidget->setItem(row, 4, album);
        ui->love_tableWidget->setItem(row, 5, duration);
    }

    qDebug() << "成功添加" << loveList->count() << "首歌曲到我喜欢表格";
}

void MainWindow::saveloveListToJson()
{
    QString savePath = QDir::homePath() + "/MusicPlayer";
    QDir dir(savePath);
    if (!dir.exists())
        dir.mkpath(savePath);

    QFile file(savePath + "/loveList.json");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "无法打开文件用于写入:" << file.fileName();
        return;
    }

    QJsonArray jsonArray;
    for (const song &s : *loveList) {
        QJsonObject obj;
        obj["title"] = s.title;
        obj["artist"] = s.artist;
        obj["album"] = s.album;
        obj["filepath"] = s.filepath;
        obj["duration"] = static_cast<qint64>(s.duration);
        obj["isloved"] = s.isloved;

        QByteArray bytes;
           QBuffer buffer(&bytes);
           buffer.open(QIODevice::WriteOnly);
           s.coverart.save(&buffer, "PNG"); // 保存为 PNG 格式
           obj["coverart"] = QString::fromLatin1(bytes.toBase64());
        jsonArray.append(obj);
    }

    QJsonDocument doc(jsonArray);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    qDebug() << "已保存我喜欢歌单到:" << file.fileName();
}

void MainWindow::loadloveListFromJson()
{

    QString filePath = QDir::homePath() + "/MusicPlayer/loveList.json";
    QFile file(filePath);
    if (!file.exists()) {
        qDebug() << "未找到 loveList.json，首次运行";
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "无法打开文件读取:" << filePath;
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(data, &err);
    if (err.error != QJsonParseError::NoError) {
        qWarning() << "JSON 解析错误:" << err.errorString();
        return;
    }

    if (!doc.isArray()) {
        qWarning() << "loveList.json 格式错误";
        return;
    }

    QJsonArray arr = doc.array();
    for (const QJsonValue &val : arr) {
        QJsonObject obj = val.toObject();
        song s;
        s.title = obj["title"].toString();
        s.artist = obj["artist"].toString();
        s.album = obj["album"].toString();
        s.filepath = obj["filepath"].toString();
        s.duration = obj["duration"].toInt();
        s.isloved = obj["isloved"].toBool();
        QByteArray imgData = QByteArray::fromBase64(obj["coverart"].toString().toLatin1());
         QPixmap pix;
         if (pix.loadFromData(imgData)) {
             s.coverart = pix;
         } else {
             s.coverart = QPixmap(":/icon/defaultImage.png"); // 加载失败则设默认图
         }
        if(!loveList->contains(s))
        loveList->append(s);
    }
    syncLoveState();
    qDebug() << "成功加载" << loveList->count() << "首喜欢的歌曲";
    addToLoveTableWidget();
}

void MainWindow::syncLoveState(){
    //同步保存的我喜欢歌曲
    if(!songList || !loveList) return;
        for (auto &mainSong : *songList) {
            mainSong.isloved = false; // 先全部重置
            for (const auto &loved : *loveList) {
                if (mainSong == loved) { // 根据 operator== 比较 filepath
                    mainSong.isloved = true;
                    break;
                }
            }
        }
}

void MainWindow::toggleSongLoveFromBouWidget() {
    // 基本校验
    if (!curTable || curRow < 0 || !songList) return;

    // 保护性读取 item
    QTableWidgetItem *item = curTable->item(curRow, 1);
    if (!item) {
        qDebug() << "toggleSongLoveFromBouWidget: item is null, curRow=" << curRow;
        return;
    }

    QString filepath = item->data(Qt::UserRole).toString();
    bool oldStatus = item->data(Qt::UserRole + 1).toBool();
    bool newStatus = !oldStatus;
    if (ui->musicNamelabel->text() == "QQ音乐 听我想听") return;

    ui->isLoveBtn->setIcon(QIcon(newStatus ? ":/icon/58.png" : ":/icon/love.png"));

    // 更新所有可能包含该歌曲的列表（songList, recList, loveList）
    auto setLovedInList = [&](QList<song> *list){
        if (!list) return;
        for (int i = 0; i < list->size(); ++i) {
            if (list->at(i).filepath == filepath) {
                song tmp = list->at(i);
                tmp.isloved = newStatus;
                list->replace(i, tmp);
            }
        }
    };

    setLovedInList(songList);
    setLovedInList(recList);
    setLovedInList(loveList); // 先标记，后面根据 newStatus 决定增删

    // 处理 loveList 的增删
    if (newStatus) {
        // 添加到喜欢列表（若尚未存在）
        bool exists = false;
        if (loveList) {
            for (int i = 0; i < loveList->size(); ++i) {
                if (loveList->at(i).filepath == filepath) { exists = true; break; }
            }
            if (!exists) {
                // 从 songList 或 recList 找到该 song 的完整对象作为添加项
                bool appended = false;
                for (int i = 0; i < songList->size(); ++i) {
                    if (songList->at(i).filepath == filepath) {
                        loveList->append(songList->at(i));
                        appended = true;
                        break;
                    }
                }
                if (!appended) {
                    for (int i = 0; i < recList->size(); ++i) {
                        if (recList->at(i).filepath == filepath) {
                            loveList->append(recList->at(i));
                            appended = true;
                            break;
                        }
                    }
                }
                // 若仍未找到，则创建一个最小 song 对象以保证列表一致性
                if (!appended) {
                    song s;
                    s.filepath = filepath;
                    s.isloved = true;
                    loveList->append(s);
                }
            }
        }
    } else {
        // 取消喜欢：从 loveList 中移除所有匹配项（从后往前删除最安全）
        if (loveList) {
            for (int i = loveList->size() - 1; i >= 0; --i) {
                if (loveList->at(i).filepath == filepath) {
                    loveList->removeAt(i);
                }
            }
        }
    }

    if (curTable == ui->love_tableWidget) {
        int oldCurRow = curRow;

        // 刷新喜欢列表
        refreshTable();

        int rowCount = ui->love_tableWidget->rowCount();

        // 关键防护：curRow 一定不能越界
        if (rowCount == 0) {
            curRow = -1;
            ui->musicNamelabel->setText("QQ音乐 听我想听");
            ui->isLoveBtn->setIcon(QIcon(":/icon/love.png"));
            return;
        }

        // 如果删除的是最后一行，curRow 必须指到新的最后一行
        if (oldCurRow >= rowCount)
            curRow = rowCount - 1;
        else
            curRow = oldCurRow;

        // 此时再次访问 item 前必须防护
        QTableWidgetItem *newItem = ui->love_tableWidget->item(curRow, 1);
        if (!newItem) {
            // 意味着 refreshTable 刷新后这一行实际没有数据
            curRow = -1;
            return;
        }

        onTableCLicked(curRow);
        playSlots();

        return; //防止进入下面的 refreshTable()
    }

    // 对于其它表：统一刷新一次即可
    refreshTable();
}

void MainWindow::onPlaylistBtnClicked(){
    if(fastplaylist->isHidden()){
        fastplaylist->show();
        QPoint btnPos = ui->playListBtn->mapToGlobal(QPoint(0, ui->playListBtn->height()));
        if(!this->isMaximized()){
        fastplaylist->setFixedSize(500,715);
        fastplaylist->move(btnPos.x() - fastplaylist->width()-255, btnPos.y() - fastplaylist->height()-170);
        }
        else{
            fastplaylist->setFixedSize(550,885);
            fastplaylist->move(btnPos.x() - fastplaylist->width()+50, btnPos.y() - fastplaylist->height()-85);
        }
        fastplaylist->setList(curTable);
    }else{
        fastplaylist->hide();
    }
}

void MainWindow::onPlayListClicked(int row){
    QString text = fastplaylist->title(row)+"-"+fastplaylist->artist(row);
    ui->musicNamelabel->setText(text);
    ui->coverArtLabel->setPixmap(fastplaylist->coverart(row));
    ui->durLabel->setText(fastplaylist->duration(row));
    curRow=row;
    curTable->setCurrentCell(curRow,0);
    playSlots();
    initRecList();
    addToRecentTableWidget();
}

void MainWindow::playSlots(){//管理播放槽函数
    if(curRow==-1) return;
     QString path=curTable->item(curRow,1)->data(Qt::UserRole).toString();
    if(!Player->isPlay()||Player->currentUrl!=path){
        Player->setUrl(path);
        Player->setVolume(volumeWidget->value());
        Player->play();
        //ui->playBtn->setIcon(QIcon(":/icon/43.png"));
    }else{
       // ui->playBtn->setIcon(QIcon(":/icon/42.png"));
        Player->pause();
    }
}

void MainWindow::loadNext(){//下一首
    if(curRow==-1) return;
    int newRow=curRow+1;
    if(newRow>=curTable->rowCount()){
        newRow=0;
    }
    curRow = newRow;
    curTable->selectRow(curRow);
    playSlots();
    onTableCLicked(curRow);
}

void MainWindow::loadPrev(){//上一首
    if(curRow==-1) return;
    int newRow=curRow-1;
    if(newRow<0){
        newRow=curTable->rowCount()-1;
    }
    curRow = newRow;
    curTable->selectRow(curRow);
    playSlots();
    onTableCLicked(curRow);
}

void MainWindow::playModSlots(){
    playMod++;
    if(playMod>=3) playMod=0;

    if(playMod==0){
        ui->modBtn->setIcon(QIcon(":/icon/36.png"));
    }else if(playMod==1){
         ui->modBtn->setIcon(QIcon(":/icon/38.png"));
    }else if(playMod==2){
         ui->modBtn->setIcon(QIcon(":/icon/40.png"));
    }
   lrcWidget->playMod=playMod;
}

void MainWindow::managePlayMod(QMediaPlayer::MediaStatus status)
{
    if (status != QMediaPlayer::EndOfMedia)
        return;

    if (playMod == -1 || curTable->rowCount() == 0)
        return;

    switch (playMod)
    {
    case 0: // 顺序播放
        curRow++;
        if (curRow >= curTable->rowCount()) {
            curRow = 0;
        }
        break;

    case 2: // 循环播放
        break;

    case 1: // 随机播放
        if (curTable->rowCount() > 1) {
            int newIdx;
            do {
                newIdx = rand() % curTable->rowCount();
            } while (newIdx == curRow);  // 避免重复当前歌曲
            curRow = newIdx;
        } else {
            curRow = 0;
        }
        break;

    default:
        return;
    }

    curTable->selectRow(curRow);
    playSlots();
}

void MainWindow::musicSliderPressed(){//点击
    isSeeking=true;
}

void MainWindow::musicSliderRelessed(){//释放
    int pos=(ui->musicSlider->value()*Player->duration())/100;
    Player->setPosition(pos);
    isSeeking=false;
    Player->play();
    ui->playBtn->setIcon(QIcon(":/icon/43.png"));
}

void MainWindow::onPosChanged(int val){//非拖动更新
    if(!this->isSeeking&&Player->duration()>0){
        int process=(val * 100)/Player->duration();
        ui->musicSlider->setValue(process);
        ui->curTimelabel->setText(formatTime(val));
    }
}

void MainWindow::musicSliderMoved(int value){//拖动时更新时间
    if(isSeeking){
        int pos = (value * Player->duration()) / 100;
        ui->curTimelabel->setText(formatTime(pos));
    }
}

//初始化最近表
void MainWindow::addToRecentTableWidget(){
    ui->recent_tableWidget->setRowCount(0);
   if(!loveList ||loveList->count() == 0) {
       return;
   }

   for(int i = 0; i <recList->count(); ++i){
       const song &element = (*recList)[i]; // 使用常量引用
       if(isSongInRecentTable(element.filepath)){
           moveRecentSongToTop(element.filepath);
           continue;
       }
       int row = ui->recent_tableWidget->rowCount();
       ui->recent_tableWidget->insertRow(row);

       //封面
       QLabel* coverLabel = new QLabel();
       coverLabel->setFixedSize(48,48);
       coverLabel->setPixmap(element.coverart.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));
       coverLabel->setAlignment(Qt::AlignCenter);

       // 歌曲名
       QTableWidgetItem* title = new QTableWidgetItem(element.title);
       title->setData(Qt::UserRole, element.filepath); // 存储文件路径
       title->setData(Qt::UserRole + 1, element.isloved);//存储是否被喜欢
       title->setData(Qt::UserRole+2,element.coverart);//存储图片
       title->setData(Qt::UserRole+3,element.duration);// 时长
       // 歌手
       QTableWidgetItem *artist = new QTableWidgetItem(element.artist);

       // 喜欢按钮
       QPushButton *islovedButton = new QPushButton(this);
       islovedButton->setFixedSize(30, 30);

       // 设置初始图标
       if(element.isloved){
           islovedButton->setIcon(QIcon(":/icon/58.png"));
       } else {
           islovedButton->setIcon(QIcon(":/icon/love.png"));
       }
       islovedButton->setIconSize(QSize(25, 25));
       islovedButton->setStyleSheet(
           "QPushButton {"
           "    border: none;"
           "    background: transparent;"
           "    border-radius: 2px;"
           "}");

       // 连接喜欢按钮信号 - 使用索引
       connect(islovedButton, &QPushButton::clicked, this, [this, i, islovedButton, title]() {
          toggleSongLove_Rec(i, islovedButton, title);
       });

       // 专辑
       QTableWidgetItem *album = new QTableWidgetItem(element.album);

       // 时长
       QString durationText = formatTime(element.duration);
       QTableWidgetItem *duration = new QTableWidgetItem(durationText);
       duration->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
          //qDebug()<<1;
       // 设置到表格
       ui->recent_tableWidget->setCellWidget(row,0,coverLabel);
       ui->recent_tableWidget->setItem(row, 1, title);
       ui->recent_tableWidget->setItem(row, 2, artist);
       ui->recent_tableWidget->setCellWidget(row, 3, islovedButton);
       ui->recent_tableWidget->setItem(row, 4, album);
       ui->recent_tableWidget->setItem(row, 5, duration);
   }


}

// 检查歌曲是否已在最近播放列表中
bool MainWindow::isSongInRecentTable(const QString &filePath) {
    for(int i = 0; i < ui->recent_tableWidget->rowCount(); ++i) {
        QTableWidgetItem *item = ui->recent_tableWidget->item(i, 1);
        if(item && item->data(Qt::UserRole).toString() == filePath) {
            return true;
        }
    }
    return false;
}

// 将已存在的歌曲移动到最前面
void MainWindow::moveRecentSongToTop(const QString &filePath) {
    for(int i = 0; i < ui->recent_tableWidget->rowCount(); ++i) {
        QTableWidgetItem *item = ui->recent_tableWidget->item(i, 1);
        if(item && item->data(Qt::UserRole).toString() == filePath) {
            // 移动到第一行
            ui->recent_tableWidget->insertRow(0);
            for(int col = 0; col < ui->recent_tableWidget->columnCount(); ++col) {
                if(col == 0 || col == 3) { // 封面和按钮
                    QWidget *widget = ui->recent_tableWidget->cellWidget(i + 1, col);
                    ui->recent_tableWidget->setCellWidget(0, col, widget);
                } else {
                    QTableWidgetItem *cellItem = ui->recent_tableWidget->takeItem(i + 1, col);
                    ui->recent_tableWidget->setItem(0, col, cellItem);
                }
            }
            ui->recent_tableWidget->removeRow(i + 1);
            break;
        }
    }
}

void MainWindow::toggleSongLove_Rec(int songIndex, QPushButton* button,QTableWidgetItem*title){
    if (!recList || songIndex < 0) return;

    song *target = nullptr;
    if (songIndex >= recList->count()) return;
    song &s = (*recList)[songIndex];
    target = &s;
    bool newLoveState = !s.isloved;
    s.isloved = newLoveState;
    title->setData(Qt::UserRole + 1, newLoveState);
    for(auto &ele:*songList){//同步到本地表，防止图标不同步
        if(ele==s){
            ele.isloved=s.isloved;
            break;
        }
    }
    if (s.isloved) {
        button->setIcon(QIcon(":/icon/58.png"));
        if (!loveList->contains(s))
            loveList->append(s);
    }
    else {
        button->setIcon(QIcon(":/icon/love.png"));
        loveList->removeAll(s);
    }
        refreshTable();
}

void MainWindow::initRecList(){//初始化最近表
    if(curRow == -1 || !curTable) return;
     QTableWidgetItem* titleItem = curTable->item(curRow, 1);
     if(!titleItem) return;
     QTableWidgetItem* artistItem = curTable->item(curRow, 2);
     QTableWidgetItem* albumItem = curTable->item(curRow, 4);

    song temsong;
    temsong.title = titleItem->text();
       temsong.filepath = titleItem->data(Qt::UserRole).toString();
       temsong.isloved = titleItem->data(Qt::UserRole + 1).value<bool>();
       temsong.coverart = titleItem->data(Qt::UserRole + 2).value<QPixmap>();
       temsong.artist = artistItem->text();
       temsong.album = albumItem->text();
       temsong.duration = titleItem->data(Qt::UserRole + 3).toInt();

    recList->append(temsong);
}

void MainWindow::btnPlaySltos_love(){
    if(ui->love_tableWidget->rowCount()==0) return;
    curTable=ui->love_tableWidget;
    curRow=0;
    playSlots();
    onTableCLicked(curRow);
}
void MainWindow::btnPlaySltos_local(){
    if(ui->local_tableWidget->rowCount()==0) return;
    curTable=ui->local_tableWidget;
    curRow=0;
    playSlots();
    onTableCLicked(curRow);
}
void MainWindow::btnPlaySltos_recent(){
    if(ui->recent_tableWidget->rowCount()==0) return;
    curTable=ui->recent_tableWidget;
    curRow=0;
    playSlots();
    onTableCLicked(curRow);
}
void MainWindow::btnClearSlots_love(){
    ui->love_tableWidget->setRowCount(0);
    loveList->clear();
}
void MainWindow::btnClearSlots_local(){
     ui->local_tableWidget->setRowCount(0);
     ui->localpage_stackedWidget->setCurrentIndex(1);
     songList->clear();
}
void MainWindow::btnClearSlots_recent(){
     ui->recent_tableWidget->setRowCount(0);
     recList->clear();
}

void MainWindow::onVolumeBtnClicked(){//显示与隐藏volumewidget
    if(volumeWidget->isHidden()){
        volumeWidget->show();
        QPoint btnPos = ui->playListBtn->mapToGlobal(QPoint(0, ui->volumeBtn->height()));
        if(!this->isMaximized()){
        volumeWidget->move(btnPos.x() -  volumeWidget->width()-595, btnPos.y() -  volumeWidget->height()-135);
        }
        else{
            volumeWidget->move(btnPos.x() -  volumeWidget->width()-595, btnPos.y() -  volumeWidget->height()-55);
        }
       if(isfromLrc){// 如果是歌词界面的坐标不同
           if(!this->isMaximized()){
           volumeWidget->move(btnPos.x() -  volumeWidget->width()-740, btnPos.y() -  volumeWidget->height()-135);
           }
           else{
               volumeWidget->move(btnPos.x() -  volumeWidget->width()-740, btnPos.y() -  volumeWidget->height()-55);
           }
       }
    }else{
        volumeWidget->hide();
    }

}
