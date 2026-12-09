#include "../view/EnvironmentRenderer.h"
#include "../model/ProjectileModel.h"
#include <QDir>
#include <QDebug>
#include <QtMath>

EnvironmentRenderer::EnvironmentRenderer(QObject *parent)
    : QObject(parent),
      immersiveMode(false),
      groundTexture(nullptr),
      wallTexture(nullptr),
      skyTexture(nullptr),
      spawnTexture(nullptr)
{
}

EnvironmentRenderer::~EnvironmentRenderer()
{
    // Nettoyage des textures
    delete groundTexture;
    delete wallTexture;
    delete skyTexture;
    delete spawnTexture;
}

void EnvironmentRenderer::initialize()
{
    initializeOpenGLFunctions();
    loadTextures();
}

void EnvironmentRenderer::loadTextures()
{
    // Configurer le chemin vers le répertoire de textures
    QString texturesPath = QDir::currentPath() + "/textures/";
    qDebug() << "Looking for textures in:" << texturesPath;

    // Charger la texture du sol
    QImage groundImg;
    if (groundImg.load(texturesPath + "ground.jpg")) {
        groundTexture = new QOpenGLTexture(groundImg.mirrored());
        groundTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        groundTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        groundTexture->setWrapMode(QOpenGLTexture::Repeat);
        qDebug() << "Ground texture loaded successfully";
    } else {
        qDebug() << "Failed to load ground texture, using fallback";
        // Créer un motif en damier de secours
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                QColor color = ((x / 16) % 2 == (y / 16) % 2) ? QColor(120, 120, 120) : QColor(80, 80, 80);
                fallbackImg.setPixelColor(x, y, color);
            }
        }
        groundTexture = new QOpenGLTexture(fallbackImg);
        groundTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        groundTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        groundTexture->setWrapMode(QOpenGLTexture::Repeat);
    }

    // Charger la texture du mur
    QImage wallImg;
    if (wallImg.load(texturesPath + "wall.jpg")) {
        wallTexture = new QOpenGLTexture(wallImg.mirrored());
        wallTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        wallTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        wallTexture->setWrapMode(QOpenGLTexture::Repeat);
        qDebug() << "Wall texture loaded successfully";
    } else {
        qDebug() << "Failed to load wall texture, using fallback";
        // Créer un motif de brique de secours
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                bool isMortar = (x % 32 < 2) || (y % 16 < 2);
                QColor color = isMortar ? QColor(105, 105, 105) : QColor(150, 75, 75);
                fallbackImg.setPixelColor(x, y, color);
            }
        }
        wallTexture = new QOpenGLTexture(fallbackImg);
        wallTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        wallTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        wallTexture->setWrapMode(QOpenGLTexture::Repeat);
    }

    // Charger la texture du ciel
    QImage skyImg;
    if (skyImg.load(texturesPath + "sky.jpg")) {
        skyTexture = new QOpenGLTexture(skyImg.mirrored());
        skyTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        skyTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Sky texture loaded successfully";
    } else {
        qDebug() << "Failed to load sky texture, using fallback";
        // Créer un dégradé de secours
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int y = 0; y < 128; y++) {
            int blueValue = 205 + (y * 50 / 128);
            int greenValue = 150 + (y * 50 / 128);
            QColor color(100, greenValue, blueValue);
            for (int x = 0; x < 128; x++) {
                fallbackImg.setPixelColor(x, y, color);
            }
        }
        skyTexture = new QOpenGLTexture(fallbackImg);
        skyTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        skyTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Charger la texture de la zone d'apparition
    QImage spawnImg;
    if (spawnImg.load(texturesPath + "spawn.jpg")) {
        spawnTexture = new QOpenGLTexture(spawnImg.mirrored());
        spawnTexture->setMinificationFilter(QOpenGLTexture::Linear);
        spawnTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Spawn texture loaded successfully";
    } else {
        qDebug() << "Failed to load spawn texture, using fallback";
        // Créer un motif de grille de secours
        QImage fallbackImg(128, 128, QImage::Format_RGBA8888);
        fallbackImg.fill(QColor(0, 0, 0, 0));
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                if (x % 16 == 0 || y % 16 == 0) {
                    fallbackImg.setPixelColor(x, y, QColor(0, 255, 0, 150));
                } else {
                    fallbackImg.setPixelColor(x, y, QColor(0, 180, 0, 100));
                }
            }
        }
        spawnTexture = new QOpenGLTexture(fallbackImg);
        spawnTexture->setMinificationFilter(QOpenGLTexture::Linear);
        spawnTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }
}

void EnvironmentRenderer::setupLighting()
{
    // Activer l'éclairage uniquement en mode immersif
    if (immersiveMode) {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);

        // Configurer la position de la lumière (au-dessus de la scène)
        GLfloat lightPosition[] = { 0.0f, 5.0f, -3.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

        // Propriétés de la lumière
        GLfloat ambientLight[] = { 0.3f, 0.3f, 0.3f, 1.0f };
        GLfloat diffuseLight[] = { 0.7f, 0.7f, 0.7f, 1.0f };
        GLfloat specularLight[] = { 1.0f, 1.0f, 1.0f, 1.0f };

        glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);

        // Définir la lumière ambiante globale
        GLfloat globalAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
    } else {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
    }
}

void EnvironmentRenderer::drawSkybox()
{
    // Sauvegarder la matrice courante
    glPushMatrix();

    // Réinitialiser les rotations mais conserver la translation
    // Cette matrice est supposée être passée depuis GLRenderer
    // Nous devons reconfigurer pour utiliser seulement la translation
    glMatrixMode(GL_MODELVIEW);
    float currentMV[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, currentMV);
    
    // Reconstruire une matrice qui conserve uniquement la translation
    GLfloat skyMatrix[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        currentMV[12], currentMV[13], currentMV[14], 1.0f
    };
    glLoadMatrixf(skyMatrix);

    // Désactiver l'éclairage et l'écriture dans le buffer de profondeur pour le ciel
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);

    // Activer le culling de face arrière, dessinant uniquement les faces intérieures
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);

    // Lier la texture du ciel
    if (immersiveMode && skyTexture) {
        glEnable(GL_TEXTURE_2D);
        skyTexture->bind();
    }

    // Dessiner le dôme du ciel (hémisphère)
    float radius = 20.0f;
    int lats = 20;
    int longs = 20;

    glColor3f(1.0f, 1.0f, 1.0f); // Blanc pur pour afficher correctement les couleurs de texture

    for (int i = 0; i <= lats; i++) {
        float lat0 = M_PI * (-0.5f + (float)(i - 1) / lats);
        float z0 = sin(lat0);
        float zr0 = cos(lat0);

        float lat1 = M_PI * (-0.5f + (float)i / lats);
        float z1 = sin(lat1);
        float zr1 = cos(lat1);

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= longs; j++) {
            float lng = 2 * M_PI * (float)j / longs;
            float x = cos(lng);
            float y = sin(lng);

            float s0 = (float)j / longs;
            float t0 = (float)(i - 1) / lats;
            float s1 = (float)j / longs;
            float t1 = (float)i / lats;

            if (immersiveMode && skyTexture) {
                glTexCoord2f(s0, t0);
            }
            glVertex3f(x * zr0 * radius, z0 * radius, y * zr0 * radius);

            if (immersiveMode && skyTexture) {
                glTexCoord2f(s1, t1);
            }
            glVertex3f(x * zr1 * radius, z1 * radius, y * zr1 * radius);
        }
        glEnd();
    }

    // Délier la texture
    if (immersiveMode && skyTexture) {
        skyTexture->release();
        glDisable(GL_TEXTURE_2D);
    }

    // Restaurer l'état de rendu normal
    glCullFace(GL_BACK); // Restaurer le culling par défaut
    glDisable(GL_CULL_FACE);
    glDepthMask(GL_TRUE); // Réactiver l'écriture dans le buffer de profondeur

    // Réactiver l'éclairage si nécessaire
    if (immersiveMode) {
        glEnable(GL_LIGHTING);
    }

    // Restaurer la matrice
    glPopMatrix();
}

void EnvironmentRenderer::drawGround()
{
    if (immersiveMode && groundTexture) {
        // Définir les propriétés du matériau pour l'éclairage en mode immersif
        GLfloat matAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat matDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat matSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat matShininess[] = { 0.0f };

        glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);

        // Lier la texture du sol
        groundTexture->bind();

        // Activer le texturage
        glEnable(GL_TEXTURE_2D);

        // Dessiner le sol texturé
        glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 1.0f);
        // Partie grise
        glNormal3f(0.0f, 1.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, 0.0f, -2.0f);
        glTexCoord2f(4.0f, 0.0f); glVertex3f(2.0f, 0.0f, -2.0f);
        glTexCoord2f(4.0f, 10.0f); glVertex3f(2.0f, 0.0f, 8.0f);
        glTexCoord2f(0.0f, 10.0f); glVertex3f(-2.0f, 0.0f, 8.0f);
        glEnd();

        // Délier la texture du sol
        groundTexture->release();

        // Maintenant utiliser la texture de spawn pour la partie verte
        if (spawnTexture) {
            spawnTexture->bind();
            glBegin(GL_QUADS);
            glNormal3f(0.0f, 1.0f, 0.0f);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, 0.0f, 8.0f);
            glTexCoord2f(4.0f, 0.0f); glVertex3f(2.0f, 0.0f, 8.0f);
            glTexCoord2f(4.0f, 2.0f); glVertex3f(2.0f, 0.0f, 10.0f);
            glTexCoord2f(0.0f, 2.0f); glVertex3f(-2.0f, 0.0f, 10.0f);
            glEnd();
            spawnTexture->release();
        } else {
            glBegin(GL_QUADS);
            glColor3f(0.0f, 1.0f, 0.0f);
            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(-2.0f, 0.0f, 8.0f);
            glVertex3f(2.0f, 0.0f, 8.0f);
            glVertex3f(2.0f, 0.0f, 10.0f);
            glVertex3f(-2.0f, 0.0f, 10.0f);
            glEnd();
        }

        // Désactiver le texturage
        glDisable(GL_TEXTURE_2D);
    } else {
        // Code de rendu original
        glBegin(GL_QUADS);

        glColor3f(0.5f, 0.5f, 0.5f);
        glVertex3f(-2.0f, 0.0f, -2.0f);
        glVertex3f(2.0f, 0.0f, -2.0f);
        glVertex3f(2.0f, 0.0f, 8.0f);
        glVertex3f(-2.0f, 0.0f, 8.0f);

        glColor3f(0.0f, 1.0f, 0.0f);
        glVertex3f(-2.0f, 0.0f, 8.0f);
        glVertex3f(2.0f, 0.0f, 8.0f);
        glVertex3f(2.0f, 0.0f, 10.0f);
        glVertex3f(-2.0f, 0.0f, 10.0f);

        glEnd();
    }
}

void EnvironmentRenderer::drawWalls()
{
    // Hauteur du mur
    float wallHeight = 3.0f;

    if (immersiveMode && wallTexture) {
        // Définir les propriétés du matériau pour l'éclairage en mode immersif
        GLfloat matAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat matDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat matSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat matShininess[] = { 0.0f };

        glMaterialfv(GL_FRONT, GL_AMBIENT, matAmbient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);

        // Lier la texture
        wallTexture->bind();
        glEnable(GL_TEXTURE_2D);

        // Couleur blanche pour afficher la texture correctement
        glColor3f(1.0f, 1.0f, 1.0f);

        // Mur gauche (x = -2)
        glBegin(GL_QUADS);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, 0.0f, -2.0f);
        glTexCoord2f(12.0f, 0.0f); glVertex3f(-2.0f, 0.0f, 10.0f);
        glTexCoord2f(12.0f, 3.0f); glVertex3f(-2.0f, wallHeight, 10.0f);
        glTexCoord2f(0.0f, 3.0f); glVertex3f(-2.0f, wallHeight, -2.0f);
        glEnd();

        // Mur droit (x = 2)
        glBegin(GL_QUADS);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(2.0f, 0.0f, -2.0f);
        glTexCoord2f(0.0f, 3.0f); glVertex3f(2.0f, wallHeight, -2.0f);
        glTexCoord2f(12.0f, 3.0f); glVertex3f(2.0f, wallHeight, 10.0f);
        glTexCoord2f(12.0f, 0.0f); glVertex3f(2.0f, 0.0f, 10.0f);
        glEnd();

        // Mur arrière (z = -2)
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, 0.0f, -2.0f);
        glTexCoord2f(0.0f, 3.0f); glVertex3f(-2.0f, wallHeight, -2.0f);
        glTexCoord2f(4.0f, 3.0f); glVertex3f(2.0f, wallHeight, -2.0f);
        glTexCoord2f(4.0f, 0.0f); glVertex3f(2.0f, 0.0f, -2.0f);
        glEnd();

        // Mur avant (z = 10)
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, -1.0f);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-2.0f, 0.0f, 10.0f);
        glTexCoord2f(4.0f, 0.0f); glVertex3f(2.0f, 0.0f, 10.0f);
        glTexCoord2f(4.0f, 3.0f); glVertex3f(2.0f, wallHeight, 10.0f);
        glTexCoord2f(0.0f, 3.0f); glVertex3f(-2.0f, wallHeight, 10.0f);
        glEnd();

        // Délier la texture
        wallTexture->release();
        glDisable(GL_TEXTURE_2D);
    } else {
        // Code de rendu original avec gris clair
        glColor3f(0.65f, 0.65f, 0.65f);

        // Mur gauche (x = -2)
        glBegin(GL_QUADS);
        glVertex3f(-2.0f, 0.0f, -2.0f);
        glVertex3f(-2.0f, 0.0f, 10.0f);
        glVertex3f(-2.0f, wallHeight, 10.0f);
        glVertex3f(-2.0f, wallHeight, -2.0f);
        glEnd();

        // Mur droit (x = 2)
        glBegin(GL_QUADS);
        glVertex3f(2.0f, 0.0f, -2.0f);
        glVertex3f(2.0f, wallHeight, -2.0f);
        glVertex3f(2.0f, wallHeight, 10.0f);
        glVertex3f(2.0f, 0.0f, 10.0f);
        glEnd();

        // Mur arrière (z = -2)
        glBegin(GL_QUADS);
        glVertex3f(-2.0f, 0.0f, -2.0f);
        glVertex3f(-2.0f, wallHeight, -2.0f);
        glVertex3f(2.0f, wallHeight, -2.0f);
        glVertex3f(2.0f, 0.0f, -2.0f);
        glEnd();

        // Mur avant (z = 10)
        glBegin(GL_QUADS);
        glVertex3f(-2.0f, 0.0f, 10.0f);
        glVertex3f(2.0f, 0.0f, 10.0f);
        glVertex3f(2.0f, wallHeight, 10.0f);
        glVertex3f(-2.0f, wallHeight, 10.0f);
        glEnd();
    }
}

void EnvironmentRenderer::drawCylinder(float radius, float height, int segments)
{
    // Appliquer une apparence différente selon le mode immersif
    if (immersiveMode) {
        // Apparence de verre en mode immersif
        glColor4f(0.3f, 0.3f, 0.9f, 0.2f);
        // Définir les propriétés du matériau pour le verre
        GLfloat matAmbient[] = { 0.1f, 0.1f, 0.3f, 0.2f };
        GLfloat matDiffuse[] = { 0.2f, 0.2f, 0.6f, 0.2f };
        GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 0.2f };
        GLfloat matShininess[] = { 100.0f };
        
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmbient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShininess);
    } else {
        // Apparence originale pour le mode non-immersif
        glColor4f(0.0f, 0.0f, 1.0f, 0.15f);
    }

    // Pousser la matrice pour déplacer le cylindre plus près de la caméra
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -1.0f); // Déplacer le cylindre plus près de la caméra

    // Dessiner le cylindre
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float angle = i * (0.5f * M_PI / segments) + M_PI / 4;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        
        glVertex3f(x, 0.5f, z);
        glVertex3f(x, 0.5f + height, z);
    }
    glEnd();

    glPopMatrix(); // Restaurer la matrice de transformation
}

void EnvironmentRenderer::drawSpawnZone(const QVector3D& spawnPosition)
{
    // Utiliser la texture uniquement en mode immersif
    if (immersiveMode && spawnTexture) {
        // Activer le texturage
        glEnable(GL_TEXTURE_2D);
        spawnTexture->bind();

        glColor4f(1.0f, 1.0f, 1.0f, 0.7f);
        glPushMatrix();
        glTranslatef(spawnPosition.x(), spawnPosition.y(), spawnPosition.z());

        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, 0.01f, -1.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, 0.01f, -1.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 0.01f, 1.0f);
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 0.01f, 1.0f);
        glEnd();

        glPopMatrix();

        // Désactiver le texturage
        spawnTexture->release();
        glDisable(GL_TEXTURE_2D);
    } else {
        // Code de rendu original
        glColor4f(0.0f, 0.8f, 0.0f, 0.5f);
        glPushMatrix();
        glTranslatef(spawnPosition.x(), spawnPosition.y(), spawnPosition.z());

        glBegin(GL_QUADS);
        glVertex3f(-1.0f, 0.01f, -1.0f);
        glVertex3f(1.0f, 0.01f, -1.0f);
        glVertex3f(1.0f, 0.01f, 1.0f);
        glVertex3f(-1.0f, 0.01f, 1.0f);
        glEnd();

        glPopMatrix();
    }
}

void EnvironmentRenderer::drawPlayer(const QVector3D& position, float height, float radius, float rotation)
{
    glColor4f(0.1f, 0.7f, 0.2f, 1.0f); // Joueur vert

    glPushMatrix();
    glTranslatef(position.x(), position.y() + height/2, position.z());

    // Dessiner le cylindre du joueur
    int segments = 20;
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float angle = i * (2.0f * M_PI / segments);
        float x = radius * cos(angle);
        float z = radius * sin(angle);

        glVertex3f(x, -height/2, z);
        glVertex3f(x, height/2, z);
    }
    glEnd();

    // Dessiner l'indicateur de direction du joueur (un petit "nez")
    float lookAngle = qDegreesToRadians(rotation);
    float nx = radius * 1.2f * sin(lookAngle);
    float nz = radius * 1.2f * cos(lookAngle);

    glColor3f(1.0f, 0.0f, 0.0f); // Nez rouge
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, 0.0f, 0.0f); // Centre du visage du joueur
    glVertex3f(nx, 0.0f, nz);     // Pointe du nez
    glVertex3f(nx, 0.1f, nz);     // Haut du nez
    glEnd();

    glPopMatrix();
}

void EnvironmentRenderer::drawProjectileTrajectories(const QList<Projectile>& projectiles)
{
    // Augmenter la visibilité des trajectoires
    glLineWidth(2.0f);  // Ligne plus épaisse pour meilleure visibilité

    // Dessiner la trajectoire complète prédite pour tous les projectiles actifs
    for (const Projectile& p : projectiles) {
        if (p.state == ACTIVE) {
            // Ne dessiner la trajectoire que pour les projectiles actifs
            if (p.trajectory.size() >= 2) {
                // Couleur de la trajectoire en fonction de si le projectile a traversé le cylindre
                if (p.passedThroughCylinder) {
                    glColor4f(1.0f, 0.0f, 0.0f, 0.5f); // Rouge pour les projectiles manqués
                } else {
                    glColor4f(0.0f, 1.0f, 1.0f, 0.5f); // Cyan pour les projectiles normaux
                }

                glBegin(GL_LINE_STRIP);
                for (const QVector3D& point : p.trajectory) {
                    glVertex3f(point.x(), point.y(), point.z());
                }
                
                // Ajouter la position actuelle à la trajectoire affichée
                glVertex3f(p.position.x(), p.position.y(), p.position.z());
                glEnd();
            }
        }
    }

    // Remettre l'épaisseur par défaut
    glLineWidth(1.0f);
}

void EnvironmentRenderer::drawTrajectoryIntersections(const QList<Projectile>& projectiles, float cylinderRadius)
{
    // Définir la couleur pour les disques d'intersection
    glColor4f(1.0f, 0.5f, 0.0f, 0.7f); // Orange avec semi-transparence

    // Dessiner les disques d'intersection pour les projectiles actifs
    for (const Projectile& p : projectiles) {
        if (p.state == ACTIVE) {
            // Calculer la direction du rayon (du projectile vers le cylindre)
            QVector3D rayDirection = QVector3D(0, 0, -1) - p.position;
            rayDirection.normalize();
            
            // Vérifier l'intersection avec le cylindre
            QVector3D intersection;
            float intersectionAngle;
            
            // Le calcul d'intersection est complexe et nécessite d'être fait dans GLRenderer
            // Ici on dessine juste les points d'intersection s'ils sont fournis dans la trajectoire
            
            // Dessiner un disque pour chaque point d'intersection connu
            if (!p.trajectory.isEmpty()) {
                // Nous allons considérer le dernier point de la trajectoire comme point d'intersection
                QVector3D lastPoint = p.trajectory.last();
                
                glPushMatrix();
                glTranslatef(lastPoint.x(), lastPoint.y(), lastPoint.z());
                
                // Dessiner un disque à l'intersection
                int segments = 16;
                float discRadius = 0.05f;
                
                glBegin(GL_TRIANGLE_FAN);
                glVertex3f(0, 0, 0); // Centre du disque
                
                for (int i = 0; i <= segments; i++) {
                    float angle = i * 2.0f * M_PI / segments;
                    float x = discRadius * cos(angle);
                    float y = discRadius * sin(angle);
                    glVertex3f(x, y, 0);
                }
                glEnd();
                
                glPopMatrix();
            }
        }
    }
}
