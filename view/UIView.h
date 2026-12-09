#ifndef UIVIEW_H
#define UIVIEW_H

#include <QObject>
#include <QLabel>
#include <QFont>

class UIView : public QObject
{
    Q_OBJECT

public:
    explicit UIView(QObject *parent = nullptr);
    ~UIView();

    // Initialiser les composants de l'UI
    void initialize(QWidget* parentWidget);

    // Méthodes pour mettre à jour l'interface utilisateur
    void updateScoreDisplay(int score, int highScore);
    void showGameResetIndicator();

    // Accesseurs
    QLabel* getScoreLabel() const { return scoreLabel; }
    QLabel* getHighScoreLabel() const { return highScoreLabel; }
    QLabel* getVideoOutputLabel() const { return videoOutputLabel; }

public slots:
    void onScoreChanged(int newScore, int highScore);
    void onGameReset();

private:
    // Labels pour l'affichage du score
    QLabel* scoreLabel;
    QLabel* highScoreLabel;
    
    // Label pour l'affichage de la vidéo
    QLabel* videoOutputLabel;
    
    // Police pour le texte
    QFont scoreFont;
};

#endif // UIVIEW_H