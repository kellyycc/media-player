#ifndef SONG_H
#define SONG_H
#include<QString>
#include<QPixmap>
class song
{
public:
    song();
    QString title;
    QString artist;
    QString album;
    QString filepath;
    QPixmap coverart;
    int duration;
    bool isloved;
    bool operator==(const song &other) const {
           return filepath==other.filepath; // 根据文件路径判断是否相同
       }
};

#endif // SONG_H
