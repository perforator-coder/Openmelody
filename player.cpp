#include "player.h"
#include "ui_player.h"
#include <QFileDialog>
#include <QDir>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMediaMetaData>
#include <QTimer>
player::player(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::player)
{
    ui->setupUi(this);
    connect(ui->pushButton, &QPushButton::clicked, this, &player::onPushButtonClicked);
    connect(ui->action, &QAction::triggered, this, &player::onActionTriggered);
    timer = new QTimer(this);
    timer->setInterval(100);
    connect(timer,&QTimer::timeout,this,[this](){
        if(play)
        {
            qint64 count_max = player_music->duration() / 1000;
            qint64 count_curret = player_music->position() / 1000;
            ui->statusbar->showMessage(QString::number( count_curret)+"|"+QString::number( count_max));
        }
    });
    timer->start();
    this->setWindowTitle("Openmelody");
}

player::~player()
{
    delete ui;
}

void player::onActionTriggered()
{
    file_curret = QFileDialog::getOpenFileName(this,"Открытие файла",QDir::homePath(),"Аудиофайлы (*.mp3 *.flac *.wav *.ogg)");
    if(file_curret.isEmpty())
    {
        return;
    }
    this->setWindowTitle( QFileInfo(file_curret).fileName());
    player_music = new QMediaPlayer(this);
    audio = new QAudioOutput(this);
    player_music->setAudioOutput(audio);
    player_music->setSource(file_curret);
    player_music->play();

    onPushButtonClicked();
}


void player::onPushButtonClicked()
{
    if(file_curret.isEmpty()){
        return;
    }
    if(play)
    {
        player_music->pause();
        ui->pushButton->setText("|>");
        play = false;
    }
    else
    {

        player_music->play();
        ui->pushButton->setText("||");
        play = true;
    }
}

