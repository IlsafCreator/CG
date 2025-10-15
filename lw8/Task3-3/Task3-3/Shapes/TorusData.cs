using OpenTK.Mathematics;

namespace Task3_3.Shapes;

public struct TorusData
{
    public Vector3 _Position;
    public float _R;
    public float _r;
    public Matrix4 _ModelMatrix;

    public TorusData(Vector3 position, float R, float r)
    {
        _Position = position;
        _R = R;
        _r = r;
        _ModelMatrix = Matrix4.CreateTranslation(position);
    }
}

