#include "ProjectileRenderer.h"
#include <QDir>
#include <QDebug>
#include <QRandomGenerator>
#include <QtMath>
#include <OpenGL/glu.h>

ProjectileRenderer::ProjectileRenderer(QObject *parent)
    : QObject(parent), 
      immersiveMode(false),
      fruitTexture(nullptr),
      slicedTexture(nullptr),
      appleTexture(nullptr),
      appleInsideTexture(nullptr),
      appleSpikeTexture(nullptr),
      appleStemTexture(nullptr),
      pineappleTexture(nullptr),
      pineappleInsideTexture(nullptr),
      pineappleLeafTexture(nullptr),
      orangeTexture(nullptr),
      orangeInsideTexture(nullptr),
      bananaTexture(nullptr),
      bananaEdgeTexture(nullptr),
      bananaInsideTexture(nullptr),
      katanaBladeTexture(nullptr),
      katanaGuardTexture(nullptr),
      katanaHandleTexture(nullptr)
{
    // Initialisation de l'animation du katana
    katanaAnim.active = false;
    katanaAnim.progress = 0.0f;
    katanaAnim.length = 0.8f;
    katanaAnim.animationDuration = 0.3f;
}

ProjectileRenderer::~ProjectileRenderer()
{
    // Nettoyage des textures
    delete fruitTexture;
    delete slicedTexture;
    
    // Nettoyage des textures de pomme
    delete appleTexture;
    delete appleInsideTexture;
    delete appleSpikeTexture;
    delete appleStemTexture;
    
    // Nettoyage des textures d'ananas
    delete pineappleTexture;
    delete pineappleInsideTexture;
    delete pineappleLeafTexture;
    
    // Nettoyage des textures d'orange
    delete orangeTexture;
    delete orangeInsideTexture;
    
    // Nettoyage des textures de banane
    delete bananaTexture;
    delete bananaEdgeTexture;
    delete bananaInsideTexture;
    
    // Nettoyage des textures de katana
    delete katanaBladeTexture;
    delete katanaGuardTexture;
    delete katanaHandleTexture;
}

void ProjectileRenderer::initialize()
{
    initializeOpenGLFunctions();
    loadTextures();
}

void ProjectileRenderer::loadTextures()
{
    // Configuration du chemin vers les textures
    QString texturesPath = QDir::currentPath() + "/textures/";
    qDebug() << "Chargement des textures de projectiles depuis:" << texturesPath;
    
    // Charger la texture de fruit
    QImage fruitImg;
    if (fruitImg.load(texturesPath + "fruit.jpg")) {
        fruitTexture = new QOpenGLTexture(fruitImg.mirrored());
        fruitTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        fruitTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Texture de fruit chargée avec succès";
    } else {
        qDebug() << "Échec du chargement de la texture de fruit";
        // Créer un motif de secours
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                fallbackImg.setPixelColor(x, y, QColor(255, 255, 0));
            }
        }
        fruitTexture = new QOpenGLTexture(fallbackImg);
    }

    // Charger la texture tranchée
    QImage slicedImg;
    if (slicedImg.load(texturesPath + "sliced.jpg")) {
        slicedTexture = new QOpenGLTexture(slicedImg.mirrored());
        slicedTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        slicedTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Texture tranchée chargée avec succès";
    } else {
        qDebug() << "Échec du chargement de la texture tranchée";
        // Créer un motif de secours
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                fallbackImg.setPixelColor(x, y, QColor(200, 100, 0));
            }
        }
        slicedTexture = new QOpenGLTexture(fallbackImg);
    }

    // Charger les textures de pomme
    QImage appleImg;
    if (appleImg.load(texturesPath + "apple.jpg")) {
        appleTexture = new QOpenGLTexture(appleImg.mirrored());
        appleTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        appleTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage appleInsideImg;
    if (appleInsideImg.load(texturesPath + "apple_inside.jpg")) {
        appleInsideTexture = new QOpenGLTexture(appleInsideImg.mirrored());
        appleInsideTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        appleInsideTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage appleSpikeImg;
    if (appleSpikeImg.load(texturesPath + "apple_spike.jpg")) {
        appleSpikeTexture = new QOpenGLTexture(appleSpikeImg.mirrored());
        appleSpikeTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        appleSpikeTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage appleStemImg;
    if (appleStemImg.load(texturesPath + "apple_stem.jpg")) {
        appleStemTexture = new QOpenGLTexture(appleStemImg.mirrored());
        appleStemTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        appleStemTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Charger les textures d'ananas
    QImage pineappleImg;
    if (pineappleImg.load(texturesPath + "pineapple.jpg")) {
        pineappleTexture = new QOpenGLTexture(pineappleImg.mirrored());
        pineappleTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        pineappleTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage pineappleInsideImg;
    if (pineappleInsideImg.load(texturesPath + "pineapple_inside.jpg")) {
        pineappleInsideTexture = new QOpenGLTexture(pineappleInsideImg.mirrored());
        pineappleInsideTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        pineappleInsideTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage pineappleLeafImg;
    if (pineappleLeafImg.load(texturesPath + "pineapple_leaf.jpg")) {
        pineappleLeafTexture = new QOpenGLTexture(pineappleLeafImg.mirrored());
        pineappleLeafTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        pineappleLeafTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Charger les textures d'orange
    QImage orangeImg;
    if (orangeImg.load(texturesPath + "orange.jpg")) {
        orangeTexture = new QOpenGLTexture(orangeImg.mirrored());
        orangeTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        orangeTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage orangeInsideImg;
    if (orangeInsideImg.load(texturesPath + "orange_inside.jpg")) {
        orangeInsideTexture = new QOpenGLTexture(orangeInsideImg.mirrored());
        orangeInsideTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        orangeInsideTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Charger les textures de banane
    QImage bananaImg;
    if (bananaImg.load(texturesPath + "banana.jpg")) {
        bananaTexture = new QOpenGLTexture(bananaImg.mirrored());
        bananaTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        bananaTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage bananaEdgeImg;
    if (bananaEdgeImg.load(texturesPath + "banana_edge.jpg")) {
        bananaEdgeTexture = new QOpenGLTexture(bananaEdgeImg.mirrored());
        bananaEdgeTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        bananaEdgeTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    QImage bananaInsideImg;
    if (bananaInsideImg.load(texturesPath + "banana_inside.jpg")) {
        bananaInsideTexture = new QOpenGLTexture(bananaInsideImg.mirrored());
        bananaInsideTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        bananaInsideTexture->setMagnificationFilter(QOpenGLTexture::Linear);
    }

    // Charger les textures du katana
    // Texture de la lame
    QImage bladeImg;
    if (bladeImg.load(texturesPath + "lame.jpg")) {
        katanaBladeTexture = new QOpenGLTexture(bladeImg.mirrored());
        katanaBladeTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        katanaBladeTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Texture de lame chargée avec succès";
    } else {
        qDebug() << "Échec du chargement de la texture de lame, création d'une texture de secours";
        // Créer un motif de secours métallique
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                int val = 180 + (x + y) % 50;
                fallbackImg.setPixelColor(x, y, QColor(val, val, val));
            }
        }
        katanaBladeTexture = new QOpenGLTexture(fallbackImg);
    }
    
    // Texture de la garde
    QImage guardImg;
    if (guardImg.load(texturesPath + "garde.jpg")) {
        katanaGuardTexture = new QOpenGLTexture(guardImg.mirrored());
        katanaGuardTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        katanaGuardTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Texture de garde chargée avec succès";
    } else {
        qDebug() << "Échec du chargement de la texture de garde, création d'une texture de secours";
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                fallbackImg.setPixelColor(x, y, QColor(100, 50, 0));
            }
        }
        katanaGuardTexture = new QOpenGLTexture(fallbackImg);
    }
    
    // Texture de la poignée
    QImage handleImg;
    if (handleImg.load(texturesPath + "poignee.jpg")) {
        katanaHandleTexture = new QOpenGLTexture(handleImg.mirrored());
        katanaHandleTexture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        katanaHandleTexture->setMagnificationFilter(QOpenGLTexture::Linear);
        qDebug() << "Texture de poignée chargée avec succès";
    } else {
        qDebug() << "Échec du chargement de la texture de poignée, création d'une texture de secours";
        QImage fallbackImg(128, 128, QImage::Format_RGB32);
        for (int x = 0; x < 128; x++) {
            for (int y = 0; y < 128; y++) {
                bool isWrap = (x / 8) % 2 == 0;
                fallbackImg.setPixelColor(x, y, isWrap ? QColor(0, 0, 0) : QColor(100, 0, 0));
            }
        }
        katanaHandleTexture = new QOpenGLTexture(fallbackImg);
    }
}

void ProjectileRenderer::drawProjectile(const QVector3D& position)
{
    glColor3f(1.0f, 1.0f, 0.0f);
    glPushMatrix();
    glTranslatef(position.x(), position.y(), position.z());

    int lats = 16, longs = 16;
    float radius = 0.1f;

    for (int i = 0; i <= lats; i++) {
        float lat0 = M_PI * (-0.5f + (float)(i - 1) / lats);
        float z0  = sin(lat0);
        float zr0 = cos(lat0);

        float lat1 = M_PI * (-0.5f + (float)i / lats);
        float z1 = sin(lat1);
        float zr1 = cos(lat1);

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= longs; j++) {
            float lng = 2 * M_PI * (float)(j - 1) / longs;
            float x = cos(lng);
            float y = sin(lng);

            glVertex3f(radius * x * zr0, radius * y * zr0, radius * z0);
            glVertex3f(radius * x * zr1, radius * y * zr1, radius * z1);
        }
        glEnd();
    }

    glPopMatrix();
}

void ProjectileRenderer::drawProjectile(const Projectile& p)
{
    // Choisir la texture en fonction du mode immersif
    bool useTexture = immersiveMode && fruitTexture;

    if (useTexture) {
        glEnable(GL_TEXTURE_2D);
        fruitTexture->bind();
    } else {
        glColor3f(1.0f, 1.0f, 0.0f); // Jaune par défaut
    }

    glPushMatrix();
    glTranslatef(p.position.x(), p.position.y(), p.position.z());

    // Apply rotation based on rotation axis and current angle
    glRotatef(p.rotationAngle, p.rotationAxis.x(), p.rotationAxis.y(), p.rotationAxis.z());

    int lats = 16, longs = 16;
    float radius = 0.1f;

    for (int i = 0; i <= lats; i++) {
        float lat0 = M_PI * (-0.5f + (float)(i - 1) / lats);
        float z0  = sin(lat0);
        float zr0 = cos(lat0);

        float lat1 = M_PI * (-0.5f + (float)i / lats);
        float z1 = sin(lat1);
        float zr1 = cos(lat1);

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= longs; j++) {
            float lng = 2 * M_PI * (float)(j - 1) / longs;
            float x = cos(lng);
            float y = sin(lng);

            // Texture coordinates for sphere mapping
            if (useTexture) {
                float tx0 = (float)j / longs;
                float ty0 = (float)(i - 1) / lats;
                float tx1 = (float)j / longs;
                float ty1 = (float)i / lats;

                glTexCoord2f(tx0, ty0);
                glVertex3f(radius * x * zr0, radius * y * zr0, radius * z0);

                glTexCoord2f(tx1, ty1);
                glVertex3f(radius * x * zr1, radius * y * zr1, radius * z1);
            } else {
                glVertex3f(radius * x * zr0, radius * y * zr0, radius * z0);
                glVertex3f(radius * x * zr1, radius * y * zr1, radius * z1);
            }
        }
        glEnd();
    }

    if (useTexture) {
        fruitTexture->release();
        glDisable(GL_TEXTURE_2D);
    }

    glPopMatrix();
}

void ProjectileRenderer::drawProjectileByType(const Projectile& p)
{
    switch(p.type) {
    case SPIKY_APPLE:
        drawSpikyApple(p);
        break;
    case EXPLOSIVE_PINEAPPLE:
        drawExplosivePineapple(p);
        break;
    case SEGMENTED_ORANGE:
        drawSegmentedOrange(p);
        break;
    case SHARP_BANANA:
        drawSharpBanana(p);
        break;
    default: // BASIC_SPHERE
        drawProjectile(p);
        break;
    }
}

void ProjectileRenderer::drawCutProjectile(const Projectile& p)
{
    bool useTexture = immersiveMode && fruitTexture && slicedTexture;
    float radius = 0.12f;

    // Dessiner les deux moitiés du projectile coupé
    for (int i = 0; i < 2; i++) {

        if (useTexture) {
            glEnable(GL_TEXTURE_2D);
            fruitTexture->bind();
        } else {
            glColor3f(1.0f, 0.5f, 0.0f); // Orange pour les projectiles coupés
        }

        const auto& piece = p.pieces[i];
        bool isUpperHalf = piece.isUpperHalf;

        glPushMatrix();
        // Position and orient the piece according to physics
        glTranslatef(piece.position.x(), piece.position.y(), piece.position.z());
        glRotatef(piece.rotationAngle, piece.rotationAxis.x(), piece.rotationAxis.y(), piece.rotationAxis.z());

        // Orient piece according to cut normal
        QVector3D normal = piece.normal.normalized();
        QVector3D axis = QVector3D::crossProduct(QVector3D(0, 0, 1), normal);
        float angle = qRadiansToDegrees(acos(QVector3D::dotProduct(QVector3D(0, 0, 1), normal)));

        if (axis.length() > 0.001f) {
            glRotatef(angle, axis.x(), axis.y(), axis.z());
        }

        // For lower half, flip to properly orient the cut face
        if (!isUpperHalf) {
            glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        }

        // Draw exterior (orange peel)
        if(useTexture) {
            fruitTexture->bind();
            glEnable(GL_TEXTURE_2D);
            glColor3f(1.0f, 1.0f, 1.0f); // White for texture
        } else {
            glColor3f(1.0f, 0.5f, 0.0f); // Orange color
        }

        // Using direct hemisphere construction like in drawCutSpikyApple
        int slices = 32;
        int stacks = 16;
        float stackStep = M_PI / (2 * stacks);
        float sliceStep = 2 * M_PI / slices;

        // For upper half, render 0 to PI/2
        // For lower half, render -PI/2 to 0
        float startPhi = isUpperHalf ? 0 : -M_PI/2;
        //float endPhi = isUpperHalf ? M_PI/2 : 0;

        for (int stack = 0; stack < stacks; stack++) {
            float phi1 = startPhi + stack * stackStep;
            float phi2 = startPhi + (stack + 1) * stackStep;

            float y1 = radius * sin(phi1);
            float y2 = radius * sin(phi2);
            float r1 = radius * cos(phi1);
            float r2 = radius * cos(phi2);

            glBegin(GL_QUAD_STRIP);
            for (int slice = 0; slice <= slices; slice++) {
                float theta = slice * sliceStep;
                float x = cos(theta);
                float z = sin(theta);

                // Texture coordinates
                if (useTexture) {
                    float tx = (float)slice / slices;
                    float ty1 = (float)stack / stacks;
                    glTexCoord2f(tx, ty1);
                }

                // First vertex of quad
                glNormal3f(x * cos(phi1), sin(phi1), z * cos(phi1));
                glVertex3f(r1 * x, y1, r1 * z);

                // Second vertex of quad
                if (useTexture) {
                    float tx = (float)slice / slices;
                    float ty2 = (float)(stack + 1) / stacks;
                    glTexCoord2f(tx, ty2);
                }

                glNormal3f(x * cos(phi2), sin(phi2), z * cos(phi2));
                glVertex3f(r2 * x, y2, r2 * z);
            }
            glEnd();
        }

        // Draw the cut face (flat circular disk with internal texture)
        if(useTexture) {
            fruitTexture->release();
            slicedTexture->bind();
        } else {
            glColor3f(1.0f, 0.7f, 0.3f); // Orange flesh color
        }

        glBegin(GL_TRIANGLE_FAN);
        // Normal for the cut face points down for upper half, up for lower half
        float normalY = isUpperHalf ? -1.0f : 1.0f;
        glNormal3f(0.0f, normalY, 0.0f);

        // Center point of the cut face
        if (useTexture) {
            glTexCoord2f(0.5f, 0.5f);
        }
        glVertex3f(0.0f, 0.0f, 0.0f);

        // Draw the circular disk with triangular segments
        int segments = 32;
        for (int j = 0; j <= segments; j++) {
            float angle = 2.0f * M_PI * (float)j / segments;
            float x = radius * cos(angle);
            float z = radius * sin(angle);

            if (useTexture) {
                float tx = 0.5f + 0.5f * cos(angle);
                float ty = 0.5f + 0.5f * sin(angle);
                glTexCoord2f(tx, ty);
            }

            glVertex3f(x, 0.0f, z);
        }
        glEnd();


        if (useTexture) {
            slicedTexture->release();
            glDisable(GL_TEXTURE_2D);
        }

        glPopMatrix();
    }
}

void ProjectileRenderer::drawCutProjectileByType(const Projectile& p)
{
    switch(p.type) {
    case SPIKY_APPLE:
        drawCutSpikyApple(p);
        break;
    case EXPLOSIVE_PINEAPPLE:
        drawCutExplosivePineapple(p);
        break;
    case SEGMENTED_ORANGE:
        drawCutSegmentedOrange(p);
        break;
    case SHARP_BANANA:
        drawCutSharpBanana(p);
        break;
    default: // BASIC_SPHERE
        drawCutProjectile(p);
        break;
    }
}

void ProjectileRenderer::drawSpikyApple(const Projectile& p) {
    bool useTexture = immersiveMode && appleTexture && appleSpikeTexture && appleStemTexture;
    float radius = 0.15f;

    // Main body
    glPushMatrix();
    glTranslatef(p.position.x(), p.position.y(), p.position.z());
    glRotatef(p.rotationAngle, p.rotationAxis.x(), p.rotationAxis.y(), p.rotationAxis.z());

    if(useTexture) {
        appleTexture->bind();
        glEnable(GL_TEXTURE_2D);
        glColor3f(1,1,1);
    } else {
        glColor3f(0.8f, 0.1f, 0.1f); // Red color
    }

    // Draw apple body
    GLUquadric* body = gluNewQuadric();
    gluQuadricTexture(body, GL_TRUE);
    gluSphere(body, radius, 32, 32);
    gluDeleteQuadric(body);

    // Stem
    glPushMatrix();
    glTranslatef(0, radius*0.9f, 0);
    glRotatef(-90, 1, 0, 0);
    if(useTexture) appleStemTexture->bind();

    GLUquadric* stem = gluNewQuadric();
    gluQuadricTexture(stem, GL_TRUE);
    gluCylinder(stem, radius*0.1f, radius*0.05f, radius*0.5f, 8, 1);
    gluDeleteQuadric(stem);
    glPopMatrix();

    // Spikes distributed across the entire surface
    if(useTexture) appleSpikeTexture->bind();

    // Number of spikes to add
    const int numSpikes = 40;

    // Use a Fibonacci distribution to place spikes evenly on the sphere
    const float goldenRatio = (1.0f + sqrt(5.0f)) / 2.0f;

    for(int i = 0; i < numSpikes; i++) {
        // Calculate point on sphere using Fibonacci distribution
        float y = 1.0f - (i / float(numSpikes - 1)) * 2.0f;
        float radiusAtY = sqrt(1.0f - y*y);

        float theta = 2.0f * M_PI * i / goldenRatio;

        float x = radiusAtY * cos(theta);
        float z = radiusAtY * sin(theta);

        // Skip spikes near the stem area
        if (y > 0.85f)
            continue;

        // Calculate position on the apple surface and direction vector
        QVector3D spikePos(x * radius, y * radius, z * radius);

        glPushMatrix();
        // Move to the spike position on the surface
        glTranslatef(spikePos.x(), spikePos.y(), spikePos.z());

        // We need to orient the spike to point outward from the center
        // First, compute direction from center to this point (this is our desired Z axis)
        QVector3D direction = spikePos.normalized();

        // To create a rotation matrix, we need a complete orthonormal basis
        // First basis vector is our direction (which will be the new Z axis)
        QVector3D newZ = direction;

        // Pick any vector not parallel to newZ to create newX
        QVector3D temp = (abs(newZ.y()) < 0.9f) ? QVector3D(0,1,0) : QVector3D(1,0,0);
        QVector3D newX = QVector3D::crossProduct(temp, newZ).normalized();

        // Complete the basis with newY
        QVector3D newY = QVector3D::crossProduct(newZ, newX);

        // Now create a 4x4 rotation matrix that transforms from spike's default orientation
        // to our desired orientation
        GLfloat rotMatrix[16] = {
            newX.x(), newY.x(), newZ.x(), 0,
            newX.y(), newY.y(), newZ.y(), 0,
            newX.z(), newY.z(), newZ.z(), 0,
            0, 0, 0, 1
        };

        // Apply this rotation
        glMultMatrixf(rotMatrix);

        // Now draw the spike along the Z axis
        GLUquadric* spike = gluNewQuadric();
        gluQuadricTexture(spike, GL_TRUE);
        float spikeLength = radius * 0.2f;

        // Draw with Z pointing outward (spike grows along Z)
        gluCylinder(spike, radius*0.05f, 0, spikeLength, 6, 1);
        gluDeleteQuadric(spike);

        glPopMatrix();
    }

    if(useTexture) {
        glDisable(GL_TEXTURE_2D);
        appleTexture->release();
    }
    glPopMatrix();
}

void ProjectileRenderer::drawCutSpikyApple(const Projectile& p) {
    bool useTexture = immersiveMode && appleTexture && appleInsideTexture && appleSpikeTexture && appleStemTexture;
    float radius = 0.15f;

    // For each half of the cut apple (top and bottom)
    for(int i=0; i<2; i++) {
        const auto& piece = p.pieces[i];
        bool isUpperHalf = piece.isUpperHalf;

        glPushMatrix();
        // Position and orient the piece according to physics
        glTranslatef(piece.position.x(), piece.position.y(), piece.position.z());
        glRotatef(piece.rotationAngle, piece.rotationAxis.x(), piece.rotationAxis.y(), piece.rotationAxis.z());

        // Draw half-sphere apple peel (exterior)
        if(useTexture) {
            appleTexture->bind();
            glEnable(GL_TEXTURE_2D);
            glColor3f(1.0f, 1.0f, 1.0f); // White for texture
        } else {
            glColor3f(0.8f, 0.1f, 0.1f); // Red for apple
        }

        // Using a different approach for hemisphere construction
        // Draw the hemisphere directly instead of transforming coordinates
        GLUquadric* quadric = gluNewQuadric();
        gluQuadricTexture(quadric, GL_TRUE);

        // Manually construct hemisphere using triangle strips
        int slices = 32;
        int stacks = 16;
        float stackStep = M_PI / (2 * stacks);
        float sliceStep = 2 * M_PI / slices;

        // For upper half, we render 0 to PI/2 (top quarter sphere)
        // For lower half, we render -PI/2 to 0 (bottom quarter sphere)
        float startPhi = isUpperHalf ? 0 : -M_PI/2;
        //float endPhi = isUpperHalf ? M_PI/2 : 0;

        for (int stack = 0; stack < stacks; stack++) {
            float phi1 = startPhi + stack * stackStep;
            float phi2 = startPhi + (stack + 1) * stackStep;

            float y1 = radius * sin(phi1);
            float y2 = radius * sin(phi2);
            float r1 = radius * cos(phi1);
            float r2 = radius * cos(phi2);

            glBegin(GL_QUAD_STRIP);
            for (int slice = 0; slice <= slices; slice++) {
                float theta = slice * sliceStep;
                float x = cos(theta);
                float z = sin(theta);

                // Texture coordinates
                if (useTexture) {
                    float tx = (float)slice / slices;
                    float ty1 = (float)stack / stacks;
                    //float ty2 = (float)(stack + 1) / stacks;

                    glTexCoord2f(tx, ty1);
                }

                // First vertex of quad
                glNormal3f(x * cos(phi1), sin(phi1), z * cos(phi1));
                glVertex3f(r1 * x, y1, r1 * z);

                // Second vertex of quad
                if (useTexture) {
                    float tx = (float)slice / slices;
                    float ty2 = (float)(stack + 1) / stacks;
                    glTexCoord2f(tx, ty2);
                }

                glNormal3f(x * cos(phi2), sin(phi2), z * cos(phi2));
                glVertex3f(r2 * x, y2, r2 * z);
            }
            glEnd();
        }

        // Draw cut face (flat circular disk)
        if(useTexture) {
            appleTexture->release();
            appleInsideTexture->bind();
        } else {
            glColor3f(1.0f, 0.9f, 0.8f); // Light flesh color for inside
        }

        glBegin(GL_TRIANGLE_FAN);
        // The normal for the cut face points down for upper half, up for lower half
        float normalY = isUpperHalf ? -1.0f : 1.0f;
        glNormal3f(0.0f, normalY, 0.0f);

        // Center point of the cut face
        if (useTexture) {
            glTexCoord2f(0.5f, 0.5f);
        }
        glVertex3f(0.0f, 0.0f, 0.0f);

        // Points around the perimeter of the cut face
        int segments = 32;
        for (int j = 0; j <= segments; j++) {
            float angle = 2.0f * M_PI * (float)j / segments;
            float x = radius * cos(angle);
            float z = radius * sin(angle);

            if (useTexture) {
                float tx = 0.5f + 0.5f * cos(angle);
                float ty = 0.5f + 0.5f * sin(angle);
                glTexCoord2f(tx, ty);
            }

            glVertex3f(x, 0.0f, z);
        }
        glEnd();

        // Add spikes distributed across the hemisphere
        if(useTexture) {
            appleInsideTexture->release();
            appleSpikeTexture->bind();
        } else {
            glColor3f(0.6f, 0.0f, 0.0f); // Dark red for spikes
        }

        // Use Fibonacci distribution for even spike placement
        const int numSpikes = 20;
        const float goldenRatio = (1.0f + sqrt(5.0f)) / 2.0f;

        for(int s = 0; s < numSpikes; s++) {
            // Using spherical coordinates for even distribution
            float t = (float)s / numSpikes;
            float inclination = isUpperHalf ? acos(t) : acos(t -1.0f); // 0 to PI/2 or PI/2 to PI
            float azimuth = 2.0f * M_PI * s / goldenRatio;

            // Convert to Cartesian coordinates
            float x = sin(inclination) * cos(azimuth);
            float y = cos(inclination); // This gives us y-up orientation
            float z = sin(inclination) * sin(azimuth);

            // Skip spikes near the stem area for upper half
            if (isUpperHalf && y > 0.85f) {
                continue;
            }

            // Position the spike on the surface
            QVector3D spikePos(x * radius, y * radius, z * radius);

            glPushMatrix();
            glTranslatef(spikePos.x(), spikePos.y(), spikePos.z());

            // Orient spike to point outward (normal to surface)
            QVector3D direction = spikePos.normalized();

            // Create a local coordinate system for the spike
            QVector3D newZ = direction; // The spike points along this direction

            // Find perpendicular vectors to create a complete basis
            QVector3D temp = (abs(newZ.y()) < 0.9f) ? QVector3D(0, 1, 0) : QVector3D(1, 0, 0);
            QVector3D newX = QVector3D::crossProduct(temp, newZ).normalized();
            QVector3D newY = QVector3D::crossProduct(newZ, newX);

            // Build rotation matrix to align spike with the surface normal
            GLfloat rotMatrix[16] = {
                newX.x(), newY.x(), newZ.x(), 0,
                newX.y(), newY.y(), newZ.y(), 0,
                newX.z(), newY.z(), newZ.z(), 0,
                0, 0, 0, 1
            };

            glMultMatrixf(rotMatrix);

            // Create and draw the spike as a cone
            GLUquadric* spike = gluNewQuadric();
            gluQuadricTexture(spike, GL_TRUE);
            float spikeLength = radius * 0.2f;
            gluCylinder(spike, radius * 0.05f, 0, spikeLength, 6, 1);
            gluDeleteQuadric(spike);

            glPopMatrix();
        }

        // Draw stem on upper half only
        if(isUpperHalf) {
            if(useTexture) {
                appleSpikeTexture->release();
                appleStemTexture->bind();
            } else {
                glColor3f(0.5f, 0.3f, 0.0f); // Brown for stem
            }

            glPushMatrix();
            // Position stem at top of apple
            float stemY = radius * 0.9f;
            glTranslatef(0.0f, stemY, 0.0f);

            // Orient stem upward along Y axis
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

            // Draw the stem cylinder
            GLUquadric* stem = gluNewQuadric();
            gluQuadricTexture(stem, GL_TRUE);
            float stemLength = radius * 0.5f;
            gluCylinder(stem, radius * 0.1f, radius * 0.05f, stemLength, 8, 1);
            gluDeleteQuadric(stem);

            glPopMatrix();
        }

        if(useTexture) {
            // Clean up textures
            glDisable(GL_TEXTURE_2D);
            if (appleTexture->isBound()) appleTexture->release();
            if (appleInsideTexture->isBound()) appleInsideTexture->release();
            if (appleSpikeTexture->isBound()) appleSpikeTexture->release();
            if (appleStemTexture->isBound()) appleStemTexture->release();
        }

        gluDeleteQuadric(quadric);
        glPopMatrix();
    }
}

void ProjectileRenderer::drawExplosivePineapple(const Projectile& p) {
    bool useTexture = immersiveMode && pineappleTexture;
    float radius = 0.18f;
    float height = 0.4f;

    glPushMatrix();
    glTranslatef(p.position.x(), p.position.y(), p.position.z());
    glRotatef(p.rotationAngle, p.rotationAxis.x(), p.rotationAxis.y(), p.rotationAxis.z());

    // Offset the pineapple by half its height to center it
    glTranslatef(0, 0, -height/2);

    if(useTexture) {
        pineappleTexture->bind();
        glEnable(GL_TEXTURE_2D);
        glColor3f(1,1,1);
    } else {
        glColor3f(0.9f, 0.8f, 0.1f); // Yellow color
    }

    // Main body with diamond pattern
    GLUquadric* body = gluNewQuadric();
    gluQuadricTexture(body, GL_TRUE);

    // Bottom cap (disc to close the bottom)
    gluQuadricOrientation(body, GLU_INSIDE);
    gluDisk(body, 0, radius, 16, 1);

    // Cylindrical body
    gluQuadricOrientation(body, GLU_OUTSIDE);
    gluCylinder(body, radius, radius*0.8f, height, 16, 8);

    // Top cap (disc to close the top)
    glTranslatef(0, 0, height);
    gluQuadricOrientation(body, GLU_OUTSIDE);
    gluDisk(body, 0, radius*0.8f, 16, 1);

    // Top leaves
    if(useTexture) pineappleLeafTexture->bind();

    for(int i=0; i<8; i++) {
        glPushMatrix();
        glRotatef(45*i, 0, 0, 1);
        glRotatef(30, 1, 0, 0);

        GLUquadric* leaf = gluNewQuadric();
        gluQuadricTexture(leaf, GL_TRUE);
        gluCylinder(leaf, radius*0.2f, 0, height*0.6f, 6, 1);
        gluDeleteQuadric(leaf);
        glPopMatrix();
    }

    gluDeleteQuadric(body);

    if(useTexture) {
        glDisable(GL_TEXTURE_2D);
        pineappleTexture->release();
    }
    glPopMatrix();
}

void ProjectileRenderer::drawCutExplosivePineapple(const Projectile& p) {
    bool useTexture = immersiveMode && pineappleInsideTexture;
    float radius = 0.18f;
    float height = 0.4f;

    for(int i=0; i<2; i++) {
        const auto& piece = p.pieces[i];
        bool isUpperHalf = piece.isUpperHalf;

        glPushMatrix();
        glTranslatef(piece.position.x(), piece.position.y(), piece.position.z());
        glRotatef(piece.rotationAngle, piece.rotationAxis.x(), piece.rotationAxis.y(), piece.rotationAxis.z());

        // Orient piece according to the normal of the cut
        QVector3D normal = piece.normal.normalized();
        QVector3D axis = QVector3D::crossProduct(QVector3D(0,0,1), normal);
        float angle = qRadiansToDegrees(acos(QVector3D::dotProduct(QVector3D(0,0,1), normal)));

        if (axis.length() > 0.001f) {
            glRotatef(angle, axis.x(), axis.y(), axis.z());
        }

        // For the lower half, we want to rotate it 180 degrees so the cut face is facing up
        if (!isUpperHalf) {
            glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        }

        // Set up the material or color
        if(useTexture) {
            if (immersiveMode) {
                // Set material properties for lighting
                GLfloat matDiffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
                GLfloat matSpecular[] = {0.5f, 0.5f, 0.5f, 1.0f};
                GLfloat matShininess[] = {50.0f};

                glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiffuse);
                glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
                glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
            }

            pineappleTexture->bind();
            glEnable(GL_TEXTURE_2D);
            glColor3f(1.0f, 1.0f, 1.0f); // White for texture to show properly
        } else {
            glColor3f(0.9f, 0.8f, 0.1f); // Yellow color for pineapple
        }

        // Get quadric for drawing
        GLUquadric* quadric = gluNewQuadric();
        gluQuadricTexture(quadric, GL_TRUE);

        // Only half the height for each half
        float halfHeight = height / 2.0f;

        if (isUpperHalf) {
            // Upper half - top half of the body, top cap, and leaves

            // Cylindrical body (top half)
            gluQuadricOrientation(quadric, GLU_OUTSIDE);
            gluCylinder(quadric, radius, radius*0.8f, halfHeight, 16, 8);

            // Top cap (disc to close the top)
            glPushMatrix();
            glTranslatef(0, 0, halfHeight);
            gluQuadricOrientation(quadric, GLU_OUTSIDE);
            gluDisk(quadric, 0, radius*0.8f, 16, 1);

            // Top leaves
            if(useTexture) {
                pineappleLeafTexture->bind();
            } else {
                glColor3f(0.0f, 0.6f, 0.0f); // Green color for leaves
            }

            for(int j=0; j<8; j++) {
                glPushMatrix();
                glRotatef(45*j, 0, 0, 1);
                glRotatef(30, 1, 0, 0);

                gluCylinder(quadric, radius*0.2f, 0, height*0.6f, 6, 1);
                glPopMatrix();
            }
            glPopMatrix();

            // Cut face (bottom of this half)
            if(useTexture) {
                pineappleInsideTexture->bind();
            } else {
                glColor3f(1.0f, 0.9f, 0.5f); // Light yellow for inside
            }

            gluQuadricOrientation(quadric, GLU_INSIDE);
            gluDisk(quadric, 0, radius, 16, 1);

        } else {
            // Lower half - bottom cap and bottom half of the body

            // Bottom cap (disc to close the bottom)
            gluQuadricOrientation(quadric, GLU_INSIDE);
            gluDisk(quadric, 0, radius, 16, 1);

            // Cylindrical body (bottom half)
            gluQuadricOrientation(quadric, GLU_OUTSIDE);
            gluCylinder(quadric, radius, radius*0.9f, halfHeight, 16, 8);

            // Cut face (top of this half)
            glPushMatrix();
            glTranslatef(0, 0, halfHeight);

            if(useTexture) {
                pineappleInsideTexture->bind();
            } else {
                glColor3f(1.0f, 0.9f, 0.5f); // Light yellow for inside
            }

            gluQuadricOrientation(quadric, GLU_OUTSIDE);
            gluDisk(quadric, 0, radius*0.9f, 16, 1);
            glPopMatrix();
        }

        gluDeleteQuadric(quadric);

        if(useTexture) {
            glDisable(GL_TEXTURE_2D);
            if (pineappleTexture->isBound()) pineappleTexture->release();
            if (pineappleInsideTexture->isBound()) pineappleInsideTexture->release();
            if (pineappleLeafTexture && pineappleLeafTexture->isBound()) pineappleLeafTexture->release();
        }

        glPopMatrix();
    }
}

void ProjectileRenderer::drawSegmentedOrange(const Projectile& p) {
    bool useTexture = immersiveMode && orangeTexture;
    float radius = 0.12f;

    glPushMatrix();
    glTranslatef(p.position.x(), p.position.y(), p.position.z());
    glRotatef(p.rotationAngle, p.rotationAxis.x(), p.rotationAxis.y(), p.rotationAxis.z());

    if(useTexture) {
        orangeTexture->bind();
        glEnable(GL_TEXTURE_2D);
        glColor3f(1,1,1);
    } else {
        glColor3f(1,0.5f,0); // Orange color
    }

    // Main body
    GLUquadric* body = gluNewQuadric();
    gluQuadricTexture(body, GL_TRUE);
    gluSphere(body, radius, 32, 32);
    gluDeleteQuadric(body);

    // Segment lines
    if(!useTexture) {
        glColor3f(0.8f,0.4f,0);
        for(int i=0; i<12; i++) {
            glBegin(GL_LINE_STRIP);
            for(int j=0; j<=10; j++) {
                float theta = 2*M_PI*i/12;
                float phi = -M_PI/2 + M_PI*j/10;
                float x = radius * cos(theta) * cos(phi);
                float y = radius * sin(phi);
                float z = radius * sin(theta) * cos(phi);
                glVertex3f(x, y, z);
            }
            glEnd();
        }
    }

    if(useTexture) {
        glDisable(GL_TEXTURE_2D);
        orangeTexture->release();
    }
    glPopMatrix();
}

void ProjectileRenderer::drawCutSegmentedOrange(const Projectile& p) {
    bool useTexture = immersiveMode && orangeInsideTexture && orangeTexture;
    float radius = 0.12f;

    // For each half of the cut orange (top and bottom)
    for(int i=0; i<2; i++) {
        const auto& piece = p.pieces[i];
        bool isUpperHalf = piece.isUpperHalf;

        glPushMatrix();
        // Position and orient the piece according to physics
        glTranslatef(piece.position.x(), piece.position.y(), piece.position.z());
        glRotatef(piece.rotationAngle, piece.rotationAxis.x(), piece.rotationAxis.y(), piece.rotationAxis.z());

        // Orient piece according to cut normal
        QVector3D normal = piece.normal.normalized();
        QVector3D axis = QVector3D::crossProduct(QVector3D(0, 0, 1), normal);
        float angle = qRadiansToDegrees(acos(QVector3D::dotProduct(QVector3D(0, 0, 1), normal)));

        if (axis.length() > 0.001f) {
            glRotatef(angle, axis.x(), axis.y(), axis.z());
        }

        // For lower half, flip to properly orient the cut face
        if (!isUpperHalf) {
            glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        }

        // Draw exterior (orange peel)
        if(useTexture) {
            orangeTexture->bind();
            glEnable(GL_TEXTURE_2D);
            glColor3f(1.0f, 1.0f, 1.0f); // White for texture
        } else {
            glColor3f(1.0f, 0.5f, 0.0f); // Orange color
        }

        // Using direct hemisphere construction like in drawCutSpikyApple
        int slices = 32;
        int stacks = 16;
        float stackStep = M_PI / (2 * stacks);
        float sliceStep = 2 * M_PI / slices;

        // For upper half, render 0 to PI/2
        // For lower half, render -PI/2 to 0
        float startPhi = isUpperHalf ? 0 : -M_PI/2;
        //float endPhi = isUpperHalf ? M_PI/2 : 0;

        for (int stack = 0; stack < stacks; stack++) {
            float phi1 = startPhi + stack * stackStep;
            float phi2 = startPhi + (stack + 1) * stackStep;

            float y1 = radius * sin(phi1);
            float y2 = radius * sin(phi2);
            float r1 = radius * cos(phi1);
            float r2 = radius * cos(phi2);

            glBegin(GL_QUAD_STRIP);
            for (int slice = 0; slice <= slices; slice++) {
                float theta = slice * sliceStep;
                float x = cos(theta);
                float z = sin(theta);

                // Texture coordinates
                if (useTexture) {
                    float tx = (float)slice / slices;
                    float ty1 = (float)stack / stacks;
                    glTexCoord2f(tx, ty1);
                }

                // First vertex of quad
                glNormal3f(x * cos(phi1), sin(phi1), z * cos(phi1));
                glVertex3f(r1 * x, y1, r1 * z);

                // Second vertex of quad
                if (useTexture) {
                    float tx = (float)slice / slices;
                    float ty2 = (float)(stack + 1) / stacks;
                    glTexCoord2f(tx, ty2);
                }

                glNormal3f(x * cos(phi2), sin(phi2), z * cos(phi2));
                glVertex3f(r2 * x, y2, r2 * z);
            }
            glEnd();
        }

        // Draw segment lines on the exterior
/*         if(!useTexture) {
            glColor3f(0.8f, 0.4f, 0.0f); // Darker orange for segment lines
            for(int s=0; s<12; s++) {
                glBegin(GL_LINE_STRIP);
                int steps = isUpperHalf ? 8 : 8;
                for(int j=0; j<=steps; j++) {
                    float theta = 2*M_PI*s/12;
                    // Calculate phi based on whether it's upper or lower half
                    float phi = isUpperHalf ? (j * M_PI/2)/steps : (-M_PI/2 + j * M_PI/2)/steps;

                    float x = radius * cos(theta) * cos(phi);
                    float y = radius * sin(phi);
                    float z = radius * sin(theta) * cos(phi);
                    glVertex3f(x, y, z);
                }
                glEnd();
            }
        } */

        // Draw the cut face (flat circular disk with internal texture)
        if(useTexture) {
            orangeTexture->release();
            orangeInsideTexture->bind();
        } else {
            glColor3f(1.0f, 0.7f, 0.3f); // Orange flesh color
        }

        glBegin(GL_TRIANGLE_FAN);
        // Normal for the cut face points down for upper half, up for lower half
        float normalY = isUpperHalf ? -1.0f : 1.0f;
        glNormal3f(0.0f, normalY, 0.0f);

        // Center point of the cut face
        if (useTexture) {
            glTexCoord2f(0.5f, 0.5f);
        }
        glVertex3f(0.0f, 0.0f, 0.0f);

        // Draw the circular disk with triangular segments
        int segments = 32;
        for (int j = 0; j <= segments; j++) {
            float angle = 2.0f * M_PI * (float)j / segments;
            float x = radius * cos(angle);
            float z = radius * sin(angle);

            if (useTexture) {
                float tx = 0.5f + 0.5f * cos(angle);
                float ty = 0.5f + 0.5f * sin(angle);
                glTexCoord2f(tx, ty);
            }

            glVertex3f(x, 0.0f, z);
        }
        glEnd();

        // Add orange segment lines on the cut face
/*         if(!useTexture) {
            glColor3f(1.0f, 0.6f, 0.2f); // Slightly darker orange for segment lines
            for(int s=0; s<12; s++) {
                glBegin(GL_LINES);
                float theta = 2*M_PI*s/12;
                float x = radius * cos(theta);
                float z = radius * sin(theta);

                glVertex3f(0.0f, 0.0f, 0.0f); // Center
                glVertex3f(x, 0.0f, z); // Edge
                glEnd();
            }
        } */

        if(useTexture) {
            glDisable(GL_TEXTURE_2D);
            if (orangeTexture->isBound()) orangeTexture->release();
            if (orangeInsideTexture->isBound()) orangeInsideTexture->release();
        }

        glPopMatrix();
    }
}

void ProjectileRenderer::drawSharpBanana(const Projectile& p) {
    bool useTexture = immersiveMode && bananaTexture;

    glPushMatrix();
    glTranslatef(p.position.x(), p.position.y(), p.position.z());
    glRotatef(p.rotationAngle, p.rotationAxis.x(), p.rotationAxis.y(), p.rotationAxis.z());

    glTranslatef(-0.25f, -0.1f, 0.0f);

    // Create quadric for banana parts
    GLUquadric* quadric = gluNewQuadric();
    gluQuadricTexture(quadric, GL_TRUE);

    if (useTexture) {
        bananaTexture->bind();
        glEnable(GL_TEXTURE_2D);
        glColor3f(1.0f, 1.0f, 1.0f); // White for proper texture display
    } else {
        glColor3f(0.9f, 0.8f, 0.1f); // Yellow color for non-textured mode
    }

    // Material properties only if in immersive mode
    if (immersiveMode) {
        // Banana material properties
        GLfloat yellow_diffuse[] = {1.0f, 1.0f, 0.0f, 1.0f};
        GLfloat yellow_specular[] = {0.5f, 0.5f, 0.5f, 1.0f};
        GLfloat yellow_shininess = 50.0f;

        glMaterialfv(GL_FRONT, GL_DIFFUSE, yellow_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, yellow_specular);
        glMaterialf(GL_FRONT, GL_SHININESS, yellow_shininess);
    }

    // Draw a curved banana using multiple segments
    const int segments = 20;
    const float bananaLength = 0.5f;
    const float bananaRadius = 0.05f;
    const float curvature = 0.7f; // Controls how much the banana curves

    // Draw each segment of the curved banana
    for (int i = 0; i < segments; i++) {
        float t1 = (float)i / segments;
        float t2 = (float)(i + 1) / segments;

        // Calculate positions along the curve
        float angle1 = t1 * M_PI * curvature;
        float angle2 = t2 * M_PI * curvature;

        // Center of the current segment
        glPushMatrix();

        // Position along the curve
        float x1 = bananaLength * t1;
        float y1 = bananaLength * sin(angle1) * 0.5f;
        float z1 = 0.0f;

        float x2 = bananaLength * t2;
        float y2 = bananaLength * sin(angle2) * 0.5f;
        float z2 = 0.0f;

        // Calculate direction vector of this segment
        float dx = x2 - x1;
        float dy = y2 - y1;
        float dz = z2 - z1;
        float length = sqrt(dx*dx + dy*dy + dz*dz);

        // Position at the start of this segment
        glTranslatef(x1, y1, z1);

        // Align cylinder to point towards the next segment
        float angle = atan2(dy, dx) * 180.0f / M_PI;
        glRotatef(90.f, 0, 1, 0);
        glRotatef(angle, -1, 0, 0);


        // Calculate segment thickness (thinner towards the ends)
        float thicknessFactor = 1.0f - 0.7f * fabs(t1 - 0.5f) * 2.0f;
        float radius1 = bananaRadius * thicknessFactor;
        float radius2 = bananaRadius * (1.0f - 0.7f * fabs(t2 - 0.5f) * 2.0f);

        // Draw the cylinder segment
        gluCylinder(quadric, radius1, radius2, length, 16, 1);

        glPopMatrix();
    }

    // Draw the banana stem at the top end
    glPushMatrix();

    // Position stem at the end of the banana
    float stemX = bananaLength;
    float stemY = bananaLength * sin(M_PI * curvature) * 0.5f;
    glTranslatef(stemX+0.02f, stemY, 0.0f);

    // Rotate stem to follow banana curve
    float endAngle = M_PI * curvature;
    glRotatef(-90.0f, 0, 1, 0);
    glRotatef(endAngle * 180.0f / M_PI, 0, 0, 1);

    // Switch to edge texture for the stem
    if (useTexture && bananaEdgeTexture) {
        bananaTexture->release(); // Release the previous texture
        bananaEdgeTexture->bind(); // Bind the edge texture for the stem
    }

    if (immersiveMode) {
        // Stem material properties
        GLfloat brown_diffuse[] = {0.5f, 0.35f, 0.05f, 1.0f};
        GLfloat brown_specular[] = {0.2f, 0.2f, 0.2f, 1.0f};
        GLfloat brown_shininess = 30.0f;

        glMaterialfv(GL_FRONT, GL_DIFFUSE, brown_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, brown_specular);
        glMaterialf(GL_FRONT, GL_SHININESS, brown_shininess);
    } else {
        glColor3f(0.5f, 0.35f, 0.05f); // Brown color for stem
    }

    // Draw stem
    gluCylinder(quadric, 0.02f, 0.01f, 0.05f, 16, 4);
    gluQuadricOrientation(quadric, GLU_OUTSIDE);
    gluDisk(quadric, 0, 0.02, 16, 1);

    glPopMatrix();

    // Clean up
    gluDeleteQuadric(quadric);

    if (useTexture) {
        // Make sure to release the currently bound texture
        if (bananaEdgeTexture && bananaEdgeTexture->isCreated() && bananaEdgeTexture->isBound()) {
            bananaEdgeTexture->release();
        } else if (bananaTexture && bananaTexture->isCreated() && bananaTexture->isBound()) {
            bananaTexture->release();
        }
        glDisable(GL_TEXTURE_2D);
    }

    glPopMatrix();
}

void ProjectileRenderer::drawCutSharpBanana(const Projectile& p) {
    bool useTexture = immersiveMode && bananaInsideTexture && bananaTexture;
    float bananaLength = 0.5f;
    float bananaRadius = 0.05f;
    float curvature = 0.7f; // Match the same curvature from drawSharpBanana
    const int segments = 20; // Match the segments from original function

    // Draw each piece of the cut banana
    for(int i = 0; i < 2; i++) {
        const auto& piece = p.pieces[i];
        bool isBottomHalf = (i == 0); // First piece is bottom half

        // Calculate which segments belong to this half
        int startSegment = isBottomHalf ? 0 : segments / 2;
        int endSegment = isBottomHalf ? segments / 2 : segments;

        glPushMatrix();
        glTranslatef(piece.position.x(), piece.position.y(), piece.position.z());
        glRotatef(piece.rotationAngle, piece.rotationAxis.x(), piece.rotationAxis.y(), piece.rotationAxis.z());

        // Create quadric for banana parts
        GLUquadric* quadric = gluNewQuadric();
        gluQuadricTexture(quadric, GL_TRUE);

        // Position the banana similar to the original
        glTranslatef(-0.25f, -0.1f, 0.0f);

        // Material properties for the banana flesh
        if (immersiveMode) {
            GLfloat yellow_diffuse[] = {0.9f, 0.8f, 0.1f, 1.0f};
            GLfloat yellow_specular[] = {0.5f, 0.5f, 0.5f, 1.0f};
            GLfloat yellow_shininess = 50.0f;

            glMaterialfv(GL_FRONT, GL_DIFFUSE, yellow_diffuse);
            glMaterialfv(GL_FRONT, GL_SPECULAR, yellow_specular);
            glMaterialf(GL_FRONT, GL_SHININESS, yellow_shininess);
        }

        // Draw the visible segments of the banana for this half
        for (int j = startSegment; j < endSegment; j++) {
            float t1 = (float)j / segments;
            float t2 = (float)(j + 1) / segments;

            // Calculate positions along the curve
            float angle1 = t1 * M_PI * curvature;
            float angle2 = t2 * M_PI * curvature;

            // Center of the current segment
            glPushMatrix();

            // Position along the curve
            float x1 = bananaLength * t1;
            float y1 = bananaLength * sin(angle1) * 0.5f;
            float z1 = 0.0f;

            float x2 = bananaLength * t2;
            float y2 = bananaLength * sin(angle2) * 0.5f;
            float z2 = 0.0f;

            // Calculate direction vector of this segment
            float dx = x2 - x1;
            float dy = y2 - y1;
            float dz = z2 - z1;
            float length = sqrt(dx*dx + dy*dy + dz*dz);

            // Position at the start of this segment
            glTranslatef(x1, y1, z1);

            // Align cylinder to point towards the next segment
            float angle = atan2(dy, dx) * 180.0f / M_PI;
            glRotatef(90.f, 0, 1, 0);
            glRotatef(angle, -1, 0, 0);

            // Calculate segment thickness (thinner towards the ends)
            float thicknessFactor = 1.0f - 0.7f * fabs(t1 - 0.5f) * 2.0f;
            float radius1 = bananaRadius * thicknessFactor;
            float radius2 = bananaRadius * (1.0f - 0.7f * fabs(t2 - 0.5f) * 2.0f);

            // Bind appropriate texture
            if (useTexture) {
                glEnable(GL_TEXTURE_2D);
                bananaTexture->bind();
                glColor3f(1.0f, 1.0f, 1.0f);
            } else {
                glColor3f(0.9f, 0.8f, 0.1f); // Yellow color
            }

            // Draw the cylinder segment
            gluCylinder(quadric, radius1, radius2, length, 16, 1);

            // Close the segment if it's at the cut surface
            if ((isBottomHalf && j == endSegment - 1) || (!isBottomHalf && j == startSegment)) {
                // Switch to inside texture for the cut surface
                if (useTexture && bananaInsideTexture) {
                    bananaTexture->release();
                    bananaInsideTexture->bind();
                } else {
                    glColor3f(0.95f, 0.9f, 0.6f); // Light banana flesh color
                }

                // Determine which end to close
                float capRadius = isBottomHalf ? radius2 : radius1;

                // Translating to the end that needs a cap
                if (isBottomHalf) {
                    glTranslatef(0, 0, length);
                }

                // Close with a disc
                gluQuadricOrientation(quadric, GLU_OUTSIDE);
                gluDisk(quadric, 0, capRadius, 16, 1);

                // Reset the texture
                if (useTexture) {
                    bananaInsideTexture->release();
                    bananaTexture->bind();
                }
            }

            glPopMatrix();
        }

        // Draw the banana stem at the top end for the top half only
        if (!isBottomHalf) {
            glPushMatrix();

            // Position stem at the end of the banana
            float stemX = bananaLength;
            float stemY = bananaLength * sin(M_PI * curvature) * 0.5f;
            glTranslatef(stemX+0.02f, stemY, 0.0f);

            // Rotate stem to follow banana curve
            float endAngle = M_PI * curvature;
            glRotatef(-90.0f, 0, 1, 0);
            glRotatef(endAngle * 180.0f / M_PI, 0, 0, 1);

            // Switch to edge texture for the stem
            if (useTexture && bananaEdgeTexture) {
                bananaTexture->release(); // Release the previous texture
                bananaEdgeTexture->bind(); // Bind the edge texture for the stem
            }

            if (immersiveMode) {
                // Stem material properties
                GLfloat brown_diffuse[] = {0.5f, 0.35f, 0.05f, 1.0f};
                GLfloat brown_specular[] = {0.2f, 0.2f, 0.2f, 1.0f};
                GLfloat brown_shininess = 30.0f;

                glMaterialfv(GL_FRONT, GL_DIFFUSE, brown_diffuse);
                glMaterialfv(GL_FRONT, GL_SPECULAR, brown_specular);
                glMaterialf(GL_FRONT, GL_SHININESS, brown_shininess);
            } else {
                glColor3f(0.5f, 0.35f, 0.05f); // Brown color for stem
            }

            // Draw stem
            gluCylinder(quadric, 0.02f, 0.01f, 0.05f, 16, 4);
            gluQuadricOrientation(quadric, GLU_OUTSIDE);
            gluDisk(quadric, 0, 0.02, 16, 1);

            glPopMatrix();
        }

        // Close the other end of each half (the non-cut ends)
        glPushMatrix();

        if (isBottomHalf) {
            // Close the bottom end of the bottom half
            float t = 0; // First segment
            float angle = t * M_PI * curvature;
            float x = bananaLength * t;
            float y = bananaLength * sin(angle) * 0.5f;
            float z = 0.0f;

            glTranslatef(x, y, z);
            glRotatef(90.f, 0, 1, 0);

            // Calculate thickness
            float thicknessFactor = 1.0f - 0.7f * fabs(t - 0.5f) * 2.0f;
            float radius = bananaRadius * thicknessFactor;

            if (useTexture) {
                if (bananaTexture->isBound()) bananaTexture->release();
                bananaInsideTexture->bind();
            } else {
                glColor3f(0.95f, 0.9f, 0.6f); // Light banana flesh color
            }

            gluQuadricOrientation(quadric, GLU_INSIDE);
            gluDisk(quadric, 0, radius, 16, 1);
        } else {
            // No need to close the top end of the top half - the stem already does that
        }

        glPopMatrix();

        // Clean up
        gluDeleteQuadric(quadric);

        if (useTexture) {
            // Make sure to release any bound textures
            if (bananaEdgeTexture && bananaEdgeTexture->isBound()) {
                bananaEdgeTexture->release();
            }
            if (bananaInsideTexture && bananaInsideTexture->isBound()) {
                bananaInsideTexture->release();
            }
            if (bananaTexture && bananaTexture->isBound()) {
                bananaTexture->release();
            }
            glDisable(GL_TEXTURE_2D);
        }

        glPopMatrix();
    }
}

void ProjectileRenderer::startKatanaAnimation(const QVector3D& cutPos, const QVector3D& cutNormal)
{
    // Set animation parameters
    katanaAnim.active = true;
    katanaAnim.progress = 0.0f;
    katanaAnim.cutNormal = cutNormal;
    
    // Generate a random angle for the start position on a circle around the cut point
    float startAngle = QRandomGenerator::global()->generateDouble() * 2.0f * M_PI;
    float radius = 0.5f; // Radius of the circle for start/end positions
    
    // Calculate start and end positions based on this angle
    // These will be in a plane perpendicular to the cut normal
    
    // Find perpendicular vectors to the cut normal to define the cutting plane
    QVector3D upVector(0.0f, 1.0f, 0.0f); // Default up vector
    QVector3D planeVectorA = QVector3D::crossProduct(cutNormal, upVector);
    
    // If planeVectorA is too small (normal is parallel to up), use another reference vector
    if (planeVectorA.length() < 0.01f) {
        planeVectorA = QVector3D::crossProduct(cutNormal, QVector3D(1.0f, 0.0f, 0.0f));
    }
    
    planeVectorA.normalize();
    QVector3D planeVectorB = QVector3D::crossProduct(cutNormal, planeVectorA).normalized();
    
    // Calculate start and end points on this plane
    QVector3D startOffset = planeVectorA * cos(startAngle) * radius + 
                           planeVectorB * sin(startAngle) * radius;
    QVector3D endOffset = -startOffset; // The end point is opposite the start point
    
    katanaAnim.startPosition = cutPos + startOffset;
    katanaAnim.endPosition = cutPos + endOffset;
    
    // Add a random angle offset for the katana rotation
    katanaAnim.angleOffset = QRandomGenerator::global()->generateDouble() * 2.0f * M_PI;
    
    qDebug() << "Started katana animation from" << katanaAnim.startPosition 
             << "to" << katanaAnim.endPosition;
}

void ProjectileRenderer::updateKatanaAnimation(float deltaTime)
{
    if (!katanaAnim.active) return;
    
    // Update progress
    katanaAnim.progress += deltaTime / katanaAnim.animationDuration;
    
    // Complete the animation
    if (katanaAnim.progress >= 1.0f) {
        katanaAnim.active = false;
        katanaAnim.progress = 0.0f;
    }
}

void ProjectileRenderer::drawKatana(const KatanaAnimation& anim)
{
    if (!anim.active) return;
    
    // Calculate the current position based on animation progress
    // Using a slight ease-in/ease-out curve for more natural motion
    float t = anim.progress;
    if (t < 0.5f) {
        // Ease in: t^2 * 2
        t = t * t * 2.0f;
    } else {
        // Ease out: 1 - (1-t)^2 * 2
        float invT = 1.0f - t;
        t = 1.0f - (invT * invT * 2.0f);
    }
    
    QVector3D currentPos = anim.startPosition * (1.0f - t) + anim.endPosition * t;
    
    // Calculate direction vector
    QVector3D direction = (anim.endPosition - anim.startPosition).normalized();
    
    // Safety check
    if (direction.length() < 0.001f) {
        direction = QVector3D(0.0f, 0.0f, 1.0f);
    }
    
    // Save current state
    glPushMatrix();
    
    // Move to current position
    glTranslatef(currentPos.x(), currentPos.y(), currentPos.z());
    
    // Orient the katana along the direction vector
    // We need to calculate the rotation matrix that aligns the katana with our direction
    QVector3D defaultDir(0.0f, 0.0f, 1.0f); // Default katana orientation
    QVector3D rotationAxis = QVector3D::crossProduct(defaultDir, direction);
    
    // Safety check: if the vectors are parallel, choose another rotation axis
    if (rotationAxis.length() < 0.001f) {
        rotationAxis = QVector3D(0.0f, 1.0f, 0.0f);
    }
    
    float rotationAngle = qRadiansToDegrees(acos(QVector3D::dotProduct(defaultDir, direction)));
    
    // Apply the rotation to align with direction
    glRotatef(rotationAngle, rotationAxis.x(), rotationAxis.y(), rotationAxis.z());
    
    // Apply additional rotation around the katana's own axis for variety
    glRotatef(qRadiansToDegrees(anim.angleOffset), 0.0f, 0.0f, 1.0f);
    
    // Draw the katana parts
    
    // Set material properties for the blade
    if (immersiveMode) {
        GLfloat blade_ambient[] = {0.7f, 0.7f, 0.7f, 1.0f};
        GLfloat blade_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
        GLfloat blade_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
        GLfloat blade_shininess[] = {120.0f};
        
        glMaterialfv(GL_FRONT, GL_AMBIENT, blade_ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, blade_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, blade_specular);
        glMaterialfv(GL_FRONT, GL_SHININESS, blade_shininess);
    }
    
    // Draw blade
    if (katanaBladeTexture && immersiveMode) {
        glEnable(GL_TEXTURE_2D);
        katanaBladeTexture->bind();
        glColor3f(1.0f, 1.0f, 1.0f); // White for proper texture display
    } else {
        glColor3f(0.8f, 0.8f, 0.9f); // Metallic silver color
    }
    
    // Blade is a thin, elongated shape
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Orient blade along z-axis
    
    // Draw the blade using a custom shape
    float bladeLength = anim.length * 0.7f;
    float bladeWidth = anim.length * 0.03f;
    
    glBegin(GL_QUADS);
    
    // Define texture coordinates
    float texTop = 0.0f;
    float texBottom = 1.0f;
    float texLeft = 0.0f;
    float texRight = 1.0f;
    
    // Top face
    if (katanaBladeTexture && immersiveMode) {
        glTexCoord2f(texLeft, texTop);
        glVertex3f(-bladeWidth/2, 0.0f, 0.0f);
        glTexCoord2f(texRight, texTop);
        glVertex3f(bladeWidth/2, 0.0f, 0.0f);
        glTexCoord2f(texRight, texBottom);
        glVertex3f(bladeWidth/2, 0.0f, -bladeLength);
        glTexCoord2f(texLeft, texBottom);
        glVertex3f(-bladeWidth/2, 0.0f, -bladeLength);
    } else {
        glVertex3f(-bladeWidth/2, 0.0f, 0.0f);
        glVertex3f(bladeWidth/2, 0.0f, 0.0f);
        glVertex3f(bladeWidth/2, 0.0f, -bladeLength);
        glVertex3f(-bladeWidth/2, 0.0f, -bladeLength);
    }
    
    // Blade has thickness
    float bladeThickness = anim.length * 0.01f;
    
    // Side faces
    // Right side
    if (katanaBladeTexture && immersiveMode) {
        glTexCoord2f(texLeft, texTop);
        glVertex3f(bladeWidth/2, 0.0f, 0.0f);
        glTexCoord2f(texRight, texTop);
        glVertex3f(bladeWidth/2, bladeThickness, 0.0f);
        glTexCoord2f(texRight, texBottom);
        glVertex3f(bladeWidth/2, bladeThickness, -bladeLength);
        glTexCoord2f(texLeft, texBottom);
        glVertex3f(bladeWidth/2, 0.0f, -bladeLength);
    } else {
        glVertex3f(bladeWidth/2, 0.0f, 0.0f);
        glVertex3f(bladeWidth/2, bladeThickness, 0.0f);
        glVertex3f(bladeWidth/2, bladeThickness, -bladeLength);
        glVertex3f(bladeWidth/2, 0.0f, -bladeLength);
    }
    
    // Left side
    if (katanaBladeTexture && immersiveMode) {
        glTexCoord2f(texLeft, texTop);
        glVertex3f(-bladeWidth/2, 0.0f, 0.0f);
        glTexCoord2f(texLeft, texBottom);
        glVertex3f(-bladeWidth/2, 0.0f, -bladeLength);
        glTexCoord2f(texRight, texBottom);
        glVertex3f(-bladeWidth/2, bladeThickness, -bladeLength);
        glTexCoord2f(texRight, texTop);
        glVertex3f(-bladeWidth/2, bladeThickness, 0.0f);
    } else {
        glVertex3f(-bladeWidth/2, 0.0f, 0.0f);
        glVertex3f(-bladeWidth/2, 0.0f, -bladeLength);
        glVertex3f(-bladeWidth/2, bladeThickness, -bladeLength);
        glVertex3f(-bladeWidth/2, bladeThickness, 0.0f);
    }
    
    // Bottom face
    if (katanaBladeTexture && immersiveMode) {
        glTexCoord2f(texLeft, texTop);
        glVertex3f(-bladeWidth/2, bladeThickness, 0.0f);
        glTexCoord2f(texRight, texTop);
        glVertex3f(bladeWidth/2, bladeThickness, 0.0f);
        glTexCoord2f(texRight, texBottom);
        glVertex3f(bladeWidth/2, bladeThickness, -bladeLength);
        glTexCoord2f(texLeft, texBottom);
        glVertex3f(-bladeWidth/2, bladeThickness, -bladeLength);
    } else {
        glVertex3f(-bladeWidth/2, bladeThickness, 0.0f);
        glVertex3f(bladeWidth/2, bladeThickness, 0.0f);
        glVertex3f(bladeWidth/2, bladeThickness, -bladeLength);
        glVertex3f(-bladeWidth/2, bladeThickness, -bladeLength);
    }
    
    // End face
    if (katanaBladeTexture && immersiveMode) {
        glTexCoord2f(texLeft, texTop);
        glVertex3f(-bladeWidth/2, 0.0f, -bladeLength);
        glTexCoord2f(texRight, texTop);
        glVertex3f(bladeWidth/2, 0.0f, -bladeLength);
        glTexCoord2f(texRight, texBottom);
        glVertex3f(bladeWidth/2, bladeThickness, -bladeLength);
        glTexCoord2f(texLeft, texBottom);
        glVertex3f(-bladeWidth/2, bladeThickness, -bladeLength);
    } else {
        glVertex3f(-bladeWidth/2, 0.0f, -bladeLength);
        glVertex3f(bladeWidth/2, 0.0f, -bladeLength);
        glVertex3f(bladeWidth/2, bladeThickness, -bladeLength);
        glVertex3f(-bladeWidth/2, bladeThickness, -bladeLength);
    }
    
    glEnd();
    
    // Release blade texture
    if (katanaBladeTexture && immersiveMode) {
        katanaBladeTexture->release();
    }
    
    glPopMatrix();
    
    // Draw guard (tsuba)
    if (katanaGuardTexture && immersiveMode) {
        glEnable(GL_TEXTURE_2D);
        katanaGuardTexture->bind();
        glColor3f(1.0f, 1.0f, 1.0f); // White for proper texture display
    } else {
        glColor3f(0.8f, 0.7f, 0.0f); // Gold color
    }
    
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Orient guard along z-axis
    
    // Guard dimensions
    float guardWidth = anim.length * 0.08f;
    float guardHeight = guardWidth * 0.2f;
    
    // Draw guard as a cylinder
    GLUquadric* guardQuadric = gluNewQuadric();
    gluQuadricTexture(guardQuadric, GL_TRUE);
    gluCylinder(guardQuadric, guardWidth/2, guardWidth/2, guardHeight, 16, 2);
    
    // Draw top and bottom caps
    gluDisk(guardQuadric, 0.0f, guardWidth/2, 16, 1);
    
    glTranslatef(0.0f, 0.0f, guardHeight);
    gluDisk(guardQuadric, 0.0f, guardWidth/2, 16, 1);
    
    gluDeleteQuadric(guardQuadric);
    
    // Release guard texture
    if (katanaGuardTexture && immersiveMode) {
        katanaGuardTexture->release();
    }
    
    glPopMatrix();
    
    // Draw handle (tsuka)
    if (katanaHandleTexture && immersiveMode) {
        glEnable(GL_TEXTURE_2D);
        katanaHandleTexture->bind();
        glColor3f(1.0f, 1.0f, 1.0f); // White for proper texture display
    } else {
        glColor3f(0.3f, 0.1f, 0.0f); // Dark brown color
    }
    
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Orient handle along z-axis
    glTranslatef(0.0f, 0.0f, guardHeight); // Position after the guard
    
    // Handle dimensions
    float handleLength = anim.length * 0.3f;
    float handleWidth = anim.length * 0.04f;
    
    // Draw handle as a cylinder
    GLUquadric* handleQuadric = gluNewQuadric();
    gluQuadricTexture(handleQuadric, GL_TRUE);
    gluCylinder(handleQuadric, handleWidth/2, handleWidth/2, handleLength, 16, 2);
    
    // Draw bottom cap (already has one from positioning after guard)
    glTranslatef(0.0f, 0.0f, handleLength);
    gluDisk(handleQuadric, 0.0f, handleWidth/2, 16, 1);
    
    gluDeleteQuadric(handleQuadric);
    
    // Release handle texture
    if (katanaHandleTexture && immersiveMode) {
        katanaHandleTexture->release();
        glDisable(GL_TEXTURE_2D);
    }
    
    glPopMatrix();
    
    // Restore state
    glPopMatrix();
}
