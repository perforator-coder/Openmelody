#ifndef PLAYER_H
#define PLAYER_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
QT_BEGIN_NAMESPACE
namespace Ui {
class player;
}
QT_END_NAMESPACE

class player : public QMainWindow
{
    Q_OBJECT

public:
    explicit player(QWidget *parent = nullptr);
    ~player() override;

private slots:
    void onActionTriggered();

    void onPushButtonClicked();

private:
    Ui::player *ui;
    QMediaPlayer *player_music;
    QAudioOutput *audio;
    QString file_curret;
    bool play = false;
    QTimer *timer;

};
#endif // PLAYER_H
