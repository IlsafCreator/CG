using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;
using Task3_1.Shaders;
using Task3_1.Shapes;

namespace Task3_1;

public partial class Form1 : Form
{
    Shader _shader;
    ShapeStore _shapes = new();

    Matrix4 _model = Matrix4.Identity;
    Matrix4 _view = Matrix4.Identity;
    Matrix4 _projection = Matrix4.Identity;

    Vector3 _cameraPos = new();

    bool _isMousePressed = false;
    Point _lastMousePos;

    float _verticalAngle = 0;
    float _horizontalAngle = 0;
    float _cameraDistance = 5;

    public Form1()
    {
        InitializeComponent();
    }

    private void GlControlLoad(object sender, EventArgs args)
    {
        GL.ClearColor(1, 1, 1, 1);
        GL.Enable(EnableCap.DepthTest);

        _shader = new();

        UpdateCameraPosition();
        CalculateProjectionMatrix();

        _shapes.CreatePoints();
    }
    private void GlControlDisposed(object sender, EventArgs args)
    {
        _shader.Dispose();
    }

    private void GLControlPaint(object sender, PaintEventArgs e)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);

        _shader.Use();
        _shader.SetMatrix4("model", _model);
        _shader.SetMatrix4("view", _view);
        _shader.SetMatrix4("projection", _projection);
        _shader.SetVector3("lightPos", (2, 2, 2));
        _shader.SetVector3("lightColor", (1, 1, 1));
        _shader.SetVector3("viewPos", _cameraPos);

        PaintParaboloids();

        glControl1.SwapBuffers();
    }
    private void GLControlResize(object sender, EventArgs e)
    {
        GL.Viewport(0, 0, Width, Height);
        CalculateProjectionMatrix();
    }

    private void PaintParaboloids()
    {
        IReadOnlyList<ParaboloidData> paraboloids = _shapes.Paraboloids;
        _shader.SetInt("paraboloidCount", paraboloids.Count);

        for (int i = 0; i < paraboloids.Count; i++)
        {
            _shader.SetVector3($"paraboloidPositions[{i}]", paraboloids[i].Position);
            _shader.SetFloat($"paraboloidSizes[{i}]", paraboloids[i].Size);
            _shader.SetFloat($"paraboloidHeights[{i}]", paraboloids[i].MaxHeight);
        }

        _shapes.Paint();
    }

    private void CalculateProjectionMatrix()
    {
        _projection = Matrix4.CreatePerspectiveFieldOfView(MathHelper.DegreesToRadians(45), (float)glControl1.Width / (float)glControl1.Height, 0.1f, 100);
    }

    private void GLControlMouseDown(object sender, MouseEventArgs e)
    {
        if (!_isMousePressed)
        {
            _isMousePressed = true;
            _lastMousePos = e.Location;
        }
    }
    private void GLControlMouseMove(object sender, MouseEventArgs e)
    {
        if (!_isMousePressed)
            return;

        _horizontalAngle += e.X - _lastMousePos.X;
        _verticalAngle += e.Y - _lastMousePos.Y;
        _lastMousePos = e.Location;

        _verticalAngle = Math.Clamp(_verticalAngle, -89, 89);

        UpdateCameraPosition();
    }
    private void GlControlMouseUp(object sender, MouseEventArgs e)
    {
        if (_isMousePressed)
            _isMousePressed = false;
    }

    private void UpdateCameraPosition()
    {
        float horizontalAngleRad = MathHelper.DegreesToRadians(_horizontalAngle);
        float verticalAngleRad = MathHelper.DegreesToRadians(_verticalAngle);

        float x = _cameraDistance * (float)(Math.Cos(verticalAngleRad) * Math.Cos(horizontalAngleRad));
        float y = _cameraDistance * (float)(Math.Sin(verticalAngleRad));
        float z = _cameraDistance * (float)(Math.Cos(verticalAngleRad) * Math.Sin(horizontalAngleRad));

        _cameraPos = new Vector3(x, y, z);

        _view = Matrix4.LookAt(_cameraPos, Vector3.Zero, Vector3.UnitY);

        glControl1.Invalidate();
    }
}

