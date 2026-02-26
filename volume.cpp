#include "volume.h"
#include "ui_volume.h"

volume::volume(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::volume)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowSystemMenuHint);
    this->setStyleSheet("background-color:white !important");
    init();
    connect(ui->volumeSlider,&QSlider::sliderMoved,this,[=](int val){
        int volumePercent = val;
        ui->text_label->setText(QString::number(volumePercent) + "%");
        emit moved(volumePercent);
    });
    connect(ui->volumeBtn,&QPushButton::clicked,this,&volume::toggleMute);
}

volume::~volume()
{
    delete ui;
}

void volume::toggleMute(){
   isMute=!isMute;
    if(isMute){
        ui->volumeBtn->setIcon(QIcon(":/icon/35.png"));
        preVolume=ui->volumeSlider->value();
        ui->volumeSlider->setValue(0);
        ui->text_label->setText("0%");
        emit Mute();
    }else{
        ui->volumeBtn->setIcon(QIcon(":/icon/33.png"));
        if(preVolume < 0) preVolume = 25;
        if(preVolume > ui->volumeSlider->maximum())
            preVolume = ui->volumeSlider->maximum();

        ui->volumeSlider->setValue(preVolume);
        ui->text_label->setText(QString::number(preVolume)+"%");
        emit Recover();
    }
}

void volume::init(){
    ui->volumeSlider->setValue(25);
    ui->text_label->setText("25%");
}

int volume::value(){
    return ui->volumeSlider->value();
}
