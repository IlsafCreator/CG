using OpenTK.Graphics.OpenGL;
using OpenTK.Mathematics;
using lw7.Shaders;
using lw7.TextureService;

namespace lw7;

public partial class Form1 : Form
{
    Shader _shader;
    int _canvasVao;
    int _textureFrom;
    int _textureTo;
    float _time = 0;
    Vector2 _clickPosition = new();
    System.Windows.Forms.Timer _timer;
    Vector3 _cameraPos = new(0, 0, 3);


    public Form1()
    {
        InitializeComponent();

        _timer = new() { Interval = 16 };
        _timer.Tick += OnTimerTick;
    }

    private void GlControlLoad(object sender, EventArgs e)
    {
        GL.ClearColor(1, 1, 1, 1);
        GL.Enable(EnableCap.DepthTest);

        _shader = new();

        CalculateProjectionMatrix();

        CreateCanvas();

        _textureFrom = TextureLoader.Load("Images/from.jpg");
        _textureTo = TextureLoader.Load("Images/to.jpg");
    }
    private void GlControlDisposed(object sender, EventArgs e)
    {
        _shader.Dispose();
    }

    private void GLControlPaint(object sender, PaintEventArgs e)
    {
        GL.Clear(ClearBufferMask.ColorBufferBit | ClearBufferMask.DepthBufferBit);

        _shader.Use();
        var mvp = Matrix4.Identity * Matrix4.LookAt(_cameraPos, Vector3.Zero, Vector3.UnitY) * CalculateProjectionMatrix();
        _shader.SetMatrix4("mvp", mvp);
        _shader.SetFloat("time", _time);
        _shader.SetVector2("clickPos", _clickPosition);

        GL.ActiveTexture(TextureUnit.Texture0);
        GL.BindTexture(TextureTarget.Texture2D, _textureFrom);
        GL.ActiveTexture(TextureUnit.Texture1);
        GL.BindTexture(TextureTarget.Texture2D, _textureTo);

        _shader.SetInt("textureFrom", 0);
        _shader.SetInt("textureTo", 1);

        GL.BindVertexArray(_canvasVao);
        GL.DrawArrays(PrimitiveType.TriangleFan, 0, 4);

        glControl1.SwapBuffers();
    }
    private void GLControlResize(object sender, EventArgs e)
    {
        GL.Viewport(0, 0, Width, Height);
    }

    private void GlControlMouseDown(object sender, MouseEventArgs e)
    {
        _clickPosition.X = (float)0.5;
        _clickPosition.Y = (float)0.5;

        _timer.Start();
    }

    private void CreateCanvas()
    {
        float[] points =
        [
            -1,  1, 0, 0, 0,
             1,  1, 0, 1, 0,
             1, -1, 0, 1, 1,
            -1, -1, 0, 0, 1
        ];

        _canvasVao = GL.GenVertexArray();
        GL.BindVertexArray(_canvasVao);

        int vbo = GL.GenBuffer();
        GL.BindBuffer(BufferTarget.ArrayBuffer, vbo);

        ConfigurateShaders();

        GL.BufferData(BufferTarget.ArrayBuffer, points.Length * sizeof(float), points, BufferUsageHint.StaticDraw);

        GL.BindVertexArray(0);
    }

    private void ConfigurateShaders()
    {
        GL.VertexAttribPointer(0, 3, VertexAttribPointerType.Float, false, 5 * sizeof(float), 0);
        GL.EnableVertexAttribArray(0);

        GL.VertexAttribPointer(1, 2, VertexAttribPointerType.Float, false, 5 * sizeof(float), 3 * sizeof(float));
        GL.EnableVertexAttribArray(1);
    }

    private Matrix4 CalculateProjectionMatrix()
    {
        float aspectRatio = (float)glControl1.Width / glControl1.Height;
        return Matrix4.CreateOrthographicOffCenter(-aspectRatio, aspectRatio, -1, 1, (float)0.1, 100);
    }

    private void OnTimerTick(object sender, EventArgs e)
    {
        _time += (float)0.02;

        if (_time > 1.5)
        {
            _timer.Stop();
        }

        glControl1.Invalidate();
    }
}
