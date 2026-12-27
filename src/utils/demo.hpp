class Demo {
public:
    virtual bool init() = 0;
    virtual void run() = 0;
    virtual ~Demo() = default;
};