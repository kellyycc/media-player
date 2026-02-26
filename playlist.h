#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <QWidget>
#include<QTableWidget>
#include<QTableWidgetItem>
namespace Ui {
class playList;
}

class playList : public QWidget
{
    Q_OBJECT

signals:
    void doubleClicked(int row);
public:
    explicit playList(QWidget *parent = nullptr);
    ~playList();
    void setStyle();
    void init();
    void setList(QTableWidget * w);
    QString title(int row);
    QString artist(int row);
    QPixmap coverart(int row);
    QString duration(int row);
    void setCurRow(int row);
private:
    Ui::playList *ui;
};

#endif // PLAYLIST_H
