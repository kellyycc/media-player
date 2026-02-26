#include "playlist.h"
#include "ui_playlist.h"

playList::playList(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::playList)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint);
    //setAttribute(Qt::WA_TranslucentBackground);
    this->setObjectName("playList");
    ui->setupUi(this);
    init();
    setStyle();
    connect(ui->playlistWidget,&QTableWidget::doubleClicked,this,[=](const QModelIndex &index){//转发信号
        emit doubleClicked(index.row());
    });
}

playList::~playList()
{
    delete ui;
}

 void playList::setStyle(){
     // 父控件圆角背景
     setStyleSheet(
         "#playList {"
         "   background-color:white;"
         "   border-radius: 10px;"
         "}"
     );
     ui->widget1->setStyleSheet("background-color:white");
     ui->widget2->setStyleSheet("background-color:white");
}

void playList::init(){
    // 设置列数
    ui->playlistWidget->setColumnCount(3); //封面 歌曲名、歌手

    // 设置列宽
    ui->playlistWidget->setColumnWidth(0,70);     //封面
    ui->playlistWidget->setColumnWidth(1, 241);   //歌曲名
    ui->playlistWidget->setColumnWidth(2, 180);   // 歌手

    // 表格属性设置
    ui->playlistWidget->setShowGrid(false);              // 不显示网格线
    ui->playlistWidget->setAlternatingRowColors(true);   // 交替行颜色
    ui->playlistWidget->setSelectionBehavior(QAbstractItemView::SelectRows); // 整行选择
    ui->playlistWidget->setSelectionMode(QAbstractItemView::SingleSelection); // 单行选择
    ui->playlistWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);   // 不可编辑
    ui->playlistWidget->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel); // 平滑滚动
    ui->playlistWidget->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->playlistWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);//左对齐
    // 设置行高
    ui->playlistWidget->verticalHeader()->setDefaultSectionSize(70);
    ui->playlistWidget->verticalHeader()->setVisible(false); // 隐藏垂直表头
    ui->playlistWidget->setFocusPolicy(Qt::NoFocus);//取消焦点
    ui->playlistWidget->setStyleSheet(
        "QTableWidget {"
        "    background-color:transparent;"
        "    border:none;"
        "}"
        "QTableWidget::item {"
        "    background-color: rgb(240, 240, 240);"    // 偶数行颜色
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
        "    background-color:rgb(209, 209, 209);"  // 选中行颜色
        "    color: black;"
        "}"
        "QScrollBar:vertical {"
            "    width: 8px;"                           /* 滚轮宽度 */
            "    background: transparent;"              /* 背景透明 */
            "    margin: 0px;"
            "    border-radius: 4px;"
            "}"
            "QScrollBar::handle:vertical {"
            "    background: rgb(230, 230, 230);"       /* 滑块浅灰色 */
            "    min-height: 15px;"
            "    border-radius: 4px;"
            "}"
            "QScrollBar::handle:vertical:hover {"
            "    background: rgb(200, 200, 200);;"       /* 滑块悬停颜色 */
            "}"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
            "    height: 0px;"                           /* 去掉上下箭头 */
            "}"
            "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {"
            "    background: none;"
            "}"
    );
    QStringList headers;
    headers <<""<< "" << "";
    ui->playlistWidget->setHorizontalHeaderLabels(headers);
    ui->playlistWidget->verticalHeader()->setVisible(false);   // 隐藏左侧行号
    ui->playlistWidget->horizontalHeader()->setVisible(false); // 隐藏顶部列标题
}
void playList::setList(QTableWidget * w){//初始化
    if (!w) return;
    int rows = w->rowCount();
    ui->playlistWidget->setRowCount(rows);
    for(int i=0;i<rows;i++){
        QString title=w->item(i,1)->text();
        QString artist=w->item(i,2)->text();
        QString filepath=w->item(i,1)->data(Qt::UserRole).toString();
        QPixmap coverart=w->item(i,1)->data(Qt::UserRole+2).value<QPixmap>();
        QString duration = w->item(i,5)->text();

        QLabel* coverLabel = new QLabel();
        coverLabel->setFixedSize(48,48);
        coverLabel->setPixmap(coverart.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        coverLabel->setAlignment(Qt::AlignCenter);

        QTableWidgetItem * tit=new QTableWidgetItem(title);
        tit->setData(Qt::UserRole,filepath);
        tit->setData(Qt::UserRole+2,coverart);
        tit->setData(Qt::UserRole+1,duration);
        QTableWidgetItem * art = new QTableWidgetItem(artist);

        ui->playlistWidget->setCellWidget(i,0,coverLabel);
        ui->playlistWidget->setItem(i,1,tit);
        ui->playlistWidget->setItem(i,2,art);
    }
    ui->countLabel->setText(QString("共 %1 首歌").arg(ui->playlistWidget->rowCount()));
}

QString playList::title(int row){
    return ui->playlistWidget->item(row,1)->text();
}
QString playList::artist(int row){
     return ui->playlistWidget->item(row,2)->text();
}
QPixmap playList::coverart(int row){
     return ui->playlistWidget->item(row,1)->data(Qt::UserRole+2).value<QPixmap>();
}
QString playList::duration(int row){
     return ui->playlistWidget->item(row,1)->data(Qt::UserRole+1).value<QString>();
}

void playList::setCurRow(int row){
    ui->playlistWidget->setCurrentCell(row,0);
}
