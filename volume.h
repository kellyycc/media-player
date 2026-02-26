#ifndef VOLUME_H
#define VOLUME_H

#include <QWidget>

namespace Ui {
class volume;
}

class volume : public QWidget
{
    Q_OBJECT
signals:
    void moved(int val);
    void Mute();
    void Recover();
public:
    explicit volume(QWidget *parent = nullptr);
    ~volume();
    void toggleMute() ;
    bool isMute=false;
    int preVolume=25;
    void init();
    int value();
private:
    Ui::volume *ui;
};

#endif // VOLUME_H
