
#include "NetworkSceneSerializer.h"

#include <cstring>
#include <limits>

#include <glad/glad.h>
// Maximum values accepted by the serializer.
namespace
{
    constexpr std::uint32_t MAX_SCENES = 100;
    constexpr std::uint32_t MAX_MODELS_PER_SCENE = 1000;
    constexpr std::uint32_t MAX_PATH_LENGTH = 4096;
    constexpr std::uint32_t MAX_SERIALIZED_SIZE = 256u * 1024u * 1024u;

    void WriteUInt32(std::vector<char>& data, std::uint32_t value)
    {
        data.push_back(static_cast<char>((value >> 24) & 0xFF));
        data.push_back(static_cast<char>((value >> 16) & 0xFF));
        data.push_back(static_cast<char>((value >> 8) & 0xFF));
        data.push_back(static_cast<char>(value & 0xFF));
    }

    void WriteFloat(std::vector<char>& data, float value)
    {
        std::uint32_t bits;
        std::memcpy(&bits, &value, sizeof(float));
        WriteUInt32(data, bits);
    }

    void WriteString(std::vector<char>& data, const std::string& value)
    {
        WriteUInt32(data, static_cast<std::uint32_t>(value.size()));
        data.insert(data.end(), value.begin(), value.end());
    }

    void WriteGLfloat(std::vector<char>& data, GLfloat value)
    {
        static_assert(sizeof(GLfloat) == sizeof(std::uint32_t),
            "Unexpected GLfloat size");

        std::uint32_t bits;
        std::memcpy(&bits, &value, sizeof(GLfloat));

        WriteUInt32(data, bits);
    }

    bool ReadUInt32(
        const std::vector<char>& data,
        std::size_t& offset,
        std::uint32_t& value)
    {
        if (offset > data.size() || data.size() - offset < 4)
            return false;

        value =
            (static_cast<std::uint32_t>(
                static_cast<unsigned char>(data[offset])) << 24) |
            (static_cast<std::uint32_t>(
                static_cast<unsigned char>(data[offset + 1])) << 16) |
            (static_cast<std::uint32_t>(
                static_cast<unsigned char>(data[offset + 2])) << 8) |
            static_cast<std::uint32_t>(
                static_cast<unsigned char>(data[offset + 3]));

        offset += 4;
        return true;
    }

    bool ReadFloat(
        const std::vector<char>& data,
        std::size_t& offset,
        float& value)
    {
        std::uint32_t bits;

        if (!ReadUInt32(data, offset, bits))
            return false;

        std::memcpy(&value, &bits, sizeof(float));
        return true;
    }

    bool ReadString(
        const std::vector<char>& data,
        std::size_t& offset,
        std::string& value)
    {
        std::uint32_t length;

        if (!ReadUInt32(data, offset, length))
            return false;

        if (length > MAX_PATH_LENGTH ||
            offset > data.size() ||
            length > data.size() - offset)
            return false;

        value.assign(data.data() + offset, length);
        offset += length;

        return true;
    }
    bool ReadGLfloat(
        const std::vector<char>& data,
        std::size_t& offset,
        GLfloat& value)
    {
        std::uint32_t bits;

        if (!ReadUInt32(data, offset, bits))
            return false;

        static_assert(sizeof(GLfloat) == sizeof(std::uint32_t));

        std::memcpy(&value, &bits, sizeof(GLfloat));

        return true;
    }

}

std::vector<char> NetworkSceneSerializer::Serialize(
    const std::vector<NetworkSceneData>& scenes)
{
    std::vector<char> data;

    if (scenes.size() > MAX_SCENES)
        return {};

    WriteUInt32(data, static_cast<std::uint32_t>(scenes.size()));

    for (const NetworkSceneData& scene : scenes)
    {
        if (scene.models.size() > MAX_MODELS_PER_SCENE)
            return {};

        WriteUInt32(data, static_cast<std::uint32_t>(scene.sceneID));
        WriteFloat(data, scene.brightness);

        WriteUInt32(data, static_cast<std::uint32_t>(scene.models.size()));

        for (const NetworkModelData& model : scene.models)
        {
            if (model.modelPath.size() > MAX_PATH_LENGTH ||
                model.texturePath.size() > MAX_PATH_LENGTH)
                return {};

            WriteString(data, model.modelPath);
            WriteString(data, model.texturePath);

            WriteString(data, model.modelPath);
            WriteString(data, model.texturePath);

            // Serialize vertex data
            WriteUInt32(
                data,
                static_cast<std::uint32_t>(model.fullVertexData.size()));

            for (GLfloat value : model.fullVertexData)
            {
                WriteGLfloat(data, value);
            }

            WriteFloat(data, model.positionX);
            WriteFloat(data, model.positionY);
            WriteFloat(data, model.positionZ);
            WriteFloat(data, model.rotationX);
            WriteFloat(data, model.rotationY);
            WriteFloat(data, model.rotationZ);
            WriteFloat(data, model.scaleX);
            WriteFloat(data, model.scaleY);
            WriteFloat(data, model.scaleZ);

            WriteFloat(data, model.positionX);
            WriteFloat(data, model.positionY);
            WriteFloat(data, model.positionZ);

            WriteFloat(data, model.rotationX);
            WriteFloat(data, model.rotationY);
            WriteFloat(data, model.rotationZ);

            WriteFloat(data, model.scaleX);
            WriteFloat(data, model.scaleY);
            WriteFloat(data, model.scaleZ);

            if (data.size() > MAX_SERIALIZED_SIZE)
                return {};
        }
    }

    if (data.size() > MAX_SERIALIZED_SIZE)
        return {};

    return data;
}

bool NetworkSceneSerializer::Deserialize(
    const std::vector<char>& data,
    std::vector<NetworkSceneData>& scenes)
{
    if (data.size() > MAX_SERIALIZED_SIZE)
        return false;

    std::size_t offset = 0;
    std::uint32_t sceneCount;

    if (!ReadUInt32(data, offset, sceneCount))
        return false;

    if (sceneCount > MAX_SCENES)
        return false;

    std::vector<NetworkSceneData> receivedScenes;

    for (std::uint32_t i = 0; i < sceneCount; ++i)
    {
        NetworkSceneData scene;
        std::uint32_t sceneID;
        std::uint32_t modelCount;

        if (!ReadUInt32(data, offset, sceneID) ||
            !ReadFloat(data, offset, scene.brightness) ||
            !ReadUInt32(data, offset, modelCount))
            return false;

        if (sceneID > static_cast<std::uint32_t>(
                std::numeric_limits<int>::max()) ||
            modelCount > MAX_MODELS_PER_SCENE)
            return false;

        scene.sceneID = static_cast<int>(sceneID);

        for (std::uint32_t j = 0; j < modelCount; ++j)
        {
            NetworkModelData model;

            if (!ReadString(data, offset, model.modelPath) ||
                !ReadString(data, offset, model.texturePath))
                return false;

            std::uint32_t vertexCount;

            if (!ReadUInt32(data, offset, vertexCount))
                return false;

            constexpr std::uint32_t MAX_VERTEX_FLOATS = 10'000'000;

            if (vertexCount > MAX_VERTEX_FLOATS)
                return false;

            model.fullVertexData.reserve(vertexCount);

            for (std::uint32_t k = 0; k < vertexCount; ++k)
            {
                GLfloat value;

                if (!ReadGLfloat(data, offset, value))
                    return false;

                model.fullVertexData.push_back(value);
            }

            if (!ReadFloat(data, offset, model.positionX) ||
                !ReadFloat(data, offset, model.positionY) ||
                !ReadFloat(data, offset, model.positionZ) ||
                !ReadFloat(data, offset, model.rotationX) ||
                !ReadFloat(data, offset, model.rotationY) ||
                !ReadFloat(data, offset, model.rotationZ) ||
                !ReadFloat(data, offset, model.scaleX) ||
                !ReadFloat(data, offset, model.scaleY) ||
                !ReadFloat(data, offset, model.scaleZ))
                return false;

            scene.models.push_back(model);
        }

        receivedScenes.push_back(scene);
    }

    // Reject incomplete or unexpected trailing data.
    if (offset != data.size())
        return false;

    scenes = std::move(receivedScenes);
    return true;
}

std::vector<char> NetworkSceneSerializer::SerializeModels(const std::vector<NetworkModelObjectData>& models)
{
    std::vector<char> data;

    // Number of models
    WriteUInt32(data, static_cast<std::uint32_t>(models.size()));

    for (const auto& model : models)
    {
        WriteString(data, model.modelName);

        WriteUInt32(
            data,
            static_cast<std::uint32_t>(model.fullVertexData.size()));

        for (GLfloat value : model.fullVertexData)
        {
            WriteGLfloat(data, value);
        }
    }

    return data;
}

bool NetworkSceneSerializer::DeserializeModels(
    const std::vector<char>& data,
    std::vector<NetworkModelObjectData>& models)
{
    std::size_t offset = 0;

    std::uint32_t modelCount;

    if (!ReadUInt32(data, offset, modelCount))
        return false;

    if (modelCount > MAX_MODELS_PER_SCENE)
        return false;

    models.clear();
    models.reserve(modelCount);

    for (std::uint32_t modelIndex = 0;
        modelIndex < modelCount;
        ++modelIndex)
    {
        NetworkModelObjectData model;

        if (!ReadString(
            data,
            offset,
            model.modelName))
        {
            return false;
        }

        std::uint32_t vertexCount;

        if (!ReadUInt32(
            data,
            offset,
            vertexCount))
        {
            return false;
        }

        // Sanity limit to prevent malformed packets
        constexpr std::uint32_t MAX_VERTEX_FLOATS = 10'000'000;

        if (vertexCount > MAX_VERTEX_FLOATS)
            return false;

        model.fullVertexData.reserve(vertexCount);

        for (std::uint32_t vertexIndex = 0;
            vertexIndex < vertexCount;
            ++vertexIndex)
        {
            GLfloat value;

            if (!ReadGLfloat(
                data,
                offset,
                value))
            {
                return false;
            }

            model.fullVertexData.push_back(value);
        }

        models.push_back(std::move(model));
    }

    return true;
}