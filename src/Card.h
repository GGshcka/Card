#ifndef CARD_CARD_H
#define CARD_CARD_H
#include <iostream>
#include <raylib.h>
#include <raymath.h>

class Card {
public:
    Card(const char* textureFileName)
    {
        Texture2D texture = LoadTexture(textureFileName);
        model = LoadModelFromMesh(GenMeshPlane(1, (float)texture.height/(float)texture.width, 1, 1));
        model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
        rotation = MatrixRotateXYZ({DEG2RAD * 90.0f, 0, 0});
        model.transform = MatrixMultiply(model.transform, rotation);
        defaultModelMatrix = model.transform;
        position = {0, 0 ,0};
    }

    void Update(const Ray& ray, RayCollision& nearestCollision)
    {
        collision = GetRayCollisionMesh(ray,model.meshes[0],model.transform);

        rotation = MatrixRotate(Vector3Zero(), 0);

        Matrix sizeMatrix;

        Vector3 transformPosition = position;

        std::cout << collision.distance << " | " << nearestCollision.distance << std::endl;

        if (collision.hit && !scalingDecrease && (collision.distance < nearestCollision.distance)) {
            nearestCollision = collision;
            tintColor = ColorFromHSV(360, 0.0f, 1.0f + Clamp(collision.point.y/2, -1.0f, 0.0f));
            if (scalingValue < 1.5f) { scalingValue += scalingFactor; scalingIncrease = true; }
            else scalingIncrease = false;
            model.transform = defaultModelMatrix;
            sizeMatrix = MatrixScale(scalingValue, scalingValue, scalingValue);
            transformPosition = {position.x, position.y, position.z + 1.0f};
            if (!scalingIncrease) rotation = MatrixRotateXYZ({-(float)(DEG2RAD * round((collision.point.y - transformPosition.y)*30)), (float)(DEG2RAD * round((collision.point.x - transformPosition.x)*30)), 0});
        }
        else {
            tintColor = GRAY;
            scalingDecrease = true;
            if (scalingValue > 1.0f) scalingValue -= scalingFactor;
            else scalingDecrease = false;
            model.transform = defaultModelMatrix;
            sizeMatrix = MatrixScale(scalingValue, scalingValue, scalingValue);
        }

        model.transform = MatrixMultiply(model.transform, rotation);
        model.transform = MatrixMultiply(model.transform, sizeMatrix);
        model.transform = MatrixMultiply(model.transform, MatrixTranslate(transformPosition.x,transformPosition.y,transformPosition.z));
    }

    void Draw()
    {
        if (collision.hit) DrawModel(model, Vector3Zero(), 1.0f, tintColor);
        else DrawModel(model, Vector3Zero(), 1.0f, GRAY);
    }

    bool IsHit() { return collision.hit; }
    Vector3 GetPosition() { return position; }
    void SetPosition(Vector2 pos) { position = {pos.x, pos.y, 0.0f}; }

private:
    Model model;
    Matrix rotation, defaultModelMatrix;
    Vector3 position;
    RayCollision collision = { 0 };
    Color tintColor = GRAY;
    float scalingValue = 1.0f, scalingFactor = 0.2f;
    bool scalingIncrease = false, scalingDecrease = false;
};

#endif //CARD_CARD_H