// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model/GameModel.h"
#include "model/PlayerModel.h"
#include "view/GLRenderer.h"
#include "controller/GameController.h"
#include "controller/InputController.h"
#include "view/UIView.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateScoreDisplay(int newScore, int highScore);
    void resetGame();

private:
    // MVC Components
    GameModel* gameModel;
    PlayerModel* playerModel;
    GLRenderer* glRenderer;
    GameController* gameController;
    InputController* inputController;
    UIView* uiView;
};

#endif // MAINWINDOW_H
