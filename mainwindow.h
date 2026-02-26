#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include<QMainWindow>
#include <QApplication>
#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include<QPushButton>
#include<QPaintEvent>
#include <QPixmap>
#include <QPainter>
#include"song.h"
#include<QButtonGroup>
#include<QTableWidget>
#include<QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include"playlist.h"
#include"mediaplayer.h"
#include"volume.h"
#include"lyricwidget.h"

#define SKIN_PAGE 0
#define LOCAL_PAGE 1
#define LOVE_PAGE 2
#define RECENT_PAGE 3
#define HOME1_PAGE 4
#define HOME2_PAGE 5
#define SETTING_PAGE 6
#define LISTENLIST_PAGE 7

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

signals:
      void musicLoadFinished();
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void setStyle();//设置一些样式
    void set_background_Qss();//设置背景qss
    void initButtons(QPushButton*btn);//初始化按钮
    QString formatTime(int time);//处理duration
    void saveloveListToJson();//保存我喜欢文件
    void loadloveListFromJson();//加载我喜欢文件
    void syncLoveState();//同步本地表与我喜欢表
    bool isSongInRecentTable(const QString &filePath);//检查是否在最近表中
    void moveRecentSongToTop(const QString &filePath);//置顶
    void updateSongLoveStatus(const QString &filepath, bool loved);
protected:
     bool eventFilter(QObject *obj, QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override {//鼠标按下事件
        if (event->button() == Qt::LeftButton) {
            m_drag = true;
            m_dragPosition = event->globalPos() - frameGeometry().topLeft();
        }
        QMainWindow::mousePressEvent(event);
    }

    void mouseMoveEvent(QMouseEvent *event) override {//鼠标移动事件
        if (m_drag && (event->buttons() & Qt::LeftButton)) {
            move(event->globalPos() - m_dragPosition);
        }
        QMainWindow::mouseMoveEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override {//鼠标释放事件
        m_drag = false;
        QMainWindow::mouseReleaseEvent(event);
    }

public slots:
    void minBtnClicked();//点击最小化按钮
    void maxbtnClicked();//点击最大化按钮
    void closeBtnClicked();//点击关闭按钮
    void dotheme(QString path);//换肤函数
    void changePage();//换页函数
    void themebtnclicked();//点击换肤按钮
    void themeBtnClicked();//点击换肤子按钮
    void recoverthemeBtnClicked();//点击恢复按钮
    void loadLocalMusic(QString filePath);//加载音乐函数
    void localBtnClicked();//切换本地与下载页面
    void initButtongroup();//初始化按钮组
    void ButtonGroupClicked(QAbstractButton *button);//处理按钮组按下
    void addMusicSlots();//添加按钮
    void addToLocalTableWidget();//将songlist添加到tablewidget
    void initTableWidget();//初始化表
    void setupMusicTable(QTableWidget *tableWidget);//初始化表
    void setupTableHeader(QTableWidget *tableWidget);//初始化表
    void toggleSongLove(int songIndex, QPushButton* islovedButton,QTableWidgetItem*title,bool isfromlove);//处理我喜欢按钮点下
    void toggleSongLoveFromBouWidget();//处理下方的喜欢按钮
    void onTableCLicked(int row);//处理表被点击
    void addToLoveTableWidget();//添加到我喜欢
    void refreshTable();//刷新表格
    void onPlaylistBtnClicked();//显示列表
    void onPlayListClicked(int row);//音乐列表点击时
    void playSlots();//管理播放
    void loadNext();//下一首
    void loadPrev();//上一首
    void playModSlots();//管理播放模式
    void managePlayMod(QMediaPlayer::MediaStatus status);//管理播放模式
    void musicSliderPressed();//音乐Slider按下
    void musicSliderRelessed();//释放
    void onPosChanged(int val);//音乐播放改变label
    void musicSliderMoved(int val);//手动改变
    void addToRecentTableWidget();//更新最近播放表
    void toggleSongLove_Rec(int songIndex, QPushButton* islovedButton,QTableWidgetItem*title);//处理最近表中我喜欢按钮点下
    void initRecList();//初始化最近表
    void btnPlaySltos_love();//各ui界面播放按钮
    void btnPlaySltos_local();
    void btnPlaySltos_recent();
    void btnClearSlots_love();//各ui界面清空按钮
    void btnClearSlots_local();
    void btnClearSlots_recent();
    void onVolumeBtnClicked();//点下声音按钮
private:
    Ui::MainWindow *ui;
    bool m_drag = false;
    QPoint m_dragPosition;
    int playMod=0;//0-顺序播放 1-随机播放 2-循环播放
    int pageIdx=LOCAL_PAGE;
    QString centralWidgetStyle;
    QString leftWidgetStyle;
    QString topWidgetStyle;
    QString bouWidgetStyle;
    QList<song> * songList;
    QButtonGroup * buttonGroup;
    QButtonGroup * buttonGroup2;
    QTableWidget * curTable;
    int curRow=-1;
    QList<song> * loveList;
    playList * fastplaylist;
    mediaPlayer * Player;
    bool isSeeking=false;
    QList<song> *recList;
    volume * volumeWidget;
    lyricWidget * lrcWidget;
    bool isfromLrc=false;
};
#endif // MAINWINDOW_H
