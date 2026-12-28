#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtOscillator.h"
#include "../MT/MtString.h"
#include "../MT/MtVariable.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtOscillator;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class MtVariable;
class cDraw;
class rTexture;
class uGraphPatch;

// Declarations
namespace nGraphComponent { class Add; }
namespace nGraphComponent { class Base; }
namespace nGraphComponent { class BaseMap; }
namespace nGraphComponent { class Color; }
namespace nGraphComponent { class Div; }
namespace nGraphComponent { class Edge; }
namespace nGraphComponent { class Filter; }
namespace nGraphComponent { class List; }
namespace nGraphComponent { class Mul; }
namespace nGraphComponent { class Oscillator; }
namespace nGraphComponent { class Port; }
namespace nGraphComponent { class PortList; }
namespace nGraphComponent { class Sub; }
namespace nGraphComponent { class Variable; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
namespace nGraphComponent { using UIEntity = void; }
using size_t = _Sizet;
using u32 = unsigned int;

namespace nGraphComponent {
    class Port
    {
        friend class nGraphComponent::BaseMap;
        friend class nGraphComponent::Color;
        friend class nGraphComponent::Edge;
        friend class nGraphComponent::Filter;
        friend class nGraphComponent::PortList;
    public:
        enum PortType
        {
            UNKNOWN = 0,
            INPUT = 1,
            OUTPUT = 2,
        };
    public:
        Port(PortType tt);
        Port(const nGraphComponent::Port&);
        ~Port();
        nGraphComponent::Port& operator=(const nGraphComponent::Port&);
        u32 getID() const;
        nGraphComponent::Edge* getEdge();
        PortType getType() const;
        MT_CTSTR getName() const;
        void disconnect();
    private:
        u32 mType;  // offset: 0x0
        MtString mName;  // offset: 0x8
        u32 mID;  // offset: 0x10
        nGraphComponent::Edge* mpEdge;  // offset: 0x18
        nGraphComponent::Port* mpNext;  // offset: 0x20
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class PortList
    {
    public:
        PortList();
        ~PortList();
        nGraphComponent::PortList& operator=(const nGraphComponent::PortList&);
        void add(nGraphComponent::Port* p_port, MT_CTSTR name, u32 crc);
        nGraphComponent::Port* getFirstPort() const;
        nGraphComponent::Port* getNextPort(nGraphComponent::Port*) const;
        nGraphComponent::Port* getPortByID(u32 id) const;
    private:
        nGraphComponent::Port* mpFirst;  // offset: 0x0
        nGraphComponent::Port* mpLast;  // offset: 0x8
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Base : public ::MtObject
    {
        friend class nGraphComponent::List;
        friend class ::uGraphPatch;
    public:
        enum Type
        {
            UNKNOWN = 0,
            NODE = 1,
            OUTPUT = 2,
            OPERATOR = 3,
            VALUE = 4,
            EDGE = 5,
            FUNCTION = 6,
        };
    public:
        class MyDTI;
        class ListAttr;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        class ListAttr
        {
        public:
            ListAttr();
            ListAttr(const nGraphComponent::Base::ListAttr&);
            ~ListAttr();
            nGraphComponent::Base::ListAttr& operator=(const nGraphComponent::Base::ListAttr&);
        public:
            nGraphComponent::Base* mpPrev;  // offset: 0x0
            nGraphComponent::Base* mpNext;  // offset: 0x8
            nGraphComponent::List* mpList;  // offset: 0x10
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Base();
        Base(Type type);
        virtual ~Base();
        virtual void move(f32) = 0;  // vtable slot 6
        virtual void draw(cDraw*) = 0;  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        void enable(bool);
        bool isEnable() const;
        Type getType() const;
        void setType(Type);
        u32 getObjectListID() const;
        nGraphComponent::PortList& getPortList();
        nGraphComponent::Port* getPortByID(u32 id) const;
    protected:
        virtual void createPortList() {}  // vtable slot 9
    protected:
        bool mEnable;  // offset: 0x8
        u32 mType;  // offset: 0xc
        nGraphComponent::PortList mPortList;  // offset: 0x10
    private:
        ListAttr mListAttr;  // offset: 0x20
        u32 mObjectListID;  // offset: 0x38
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class BaseMap : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        BaseMap();
        virtual ~BaseMap();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        rTexture* getBaseMap() const;
        void setBaseMap(rTexture*);
        nGraphComponent::Port* getInFunc();
        nGraphComponent::Port* getOutFunc();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        rTexture* mpBaseMap;  // offset: 0x40
        nGraphComponent::Port mInFunc;  // offset: 0x48
        nGraphComponent::Port mOutFunc;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Color : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Color();
        virtual ~Color();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        nGraphComponent::Port* getInputR();
        nGraphComponent::Port* getInputG();
        nGraphComponent::Port* getInputB();
        nGraphComponent::Port* getInputA();
        nGraphComponent::Port* getOutput();
        MtColor& getColor();
        void setColor(const MtColor&);
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtColor mColor;  // offset: 0x3c
        nGraphComponent::Port mInputR;  // offset: 0x40
        nGraphComponent::Port mInputG;  // offset: 0x68
        nGraphComponent::Port mInputB;  // offset: 0x90
        nGraphComponent::Port mInputA;  // offset: 0xb8
        nGraphComponent::Port mOutput;  // offset: 0xe0
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Div : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Div(MtVariable::Type type);
        virtual ~Div();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        MtVariable& getValue();
        void setValue(const MtVariable&);
        nGraphComponent::Port* getInputA();
        nGraphComponent::Port* getInputB();
        nGraphComponent::Port* getOutput();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtVariable mValue;  // offset: 0x3c
        nGraphComponent::Port mInputA;  // offset: 0x48
        nGraphComponent::Port mInputB;  // offset: 0x70
        nGraphComponent::Port mOutput;  // offset: 0x98
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Edge : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Edge();
        virtual ~Edge();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        void connect(nGraphComponent::Base* p0, nGraphComponent::Port* port0, nGraphComponent::Base* p1, nGraphComponent::Port* port1);
        void disconnect();
        const MtVariable& getResult() const;
        void setResult(MtVariable& var);
        nGraphComponent::Base* getObject0() const;
        nGraphComponent::Port* getPort0() const;
        nGraphComponent::Base* getObject1() const;
        nGraphComponent::Port* getPort1() const;
    protected:
        virtual void createPortList() {}  // vtable slot 9
    protected:
        MtVariable mResult;  // offset: 0x3c
        nGraphComponent::Base* mpObject0;  // offset: 0x48
        nGraphComponent::Port* mpPort0;  // offset: 0x50
        nGraphComponent::Base* mpObject1;  // offset: 0x58
        nGraphComponent::Port* mpPort1;  // offset: 0x60
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Filter : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Filter();
        virtual ~Filter();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        MtColor& getColor();
        void setColor(const MtColor&);
        nGraphComponent::Port* getInputColor();
        nGraphComponent::Port* getFunction();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtColor mColor;  // offset: 0x3c
        nGraphComponent::Port mInputColor;  // offset: 0x40
        nGraphComponent::Port mFunction;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class List
    {
        friend class nGraphComponent::Base;
        friend class ::uGraphPatch;
    public:
        List();
        ~List();
        nGraphComponent::List& operator=(const nGraphComponent::List&);
        nGraphComponent::Base* getFirst() const;
        nGraphComponent::Base* getLast() const;
        nGraphComponent::Base* getPrev(nGraphComponent::Base*) const;
        nGraphComponent::Base* getNext(nGraphComponent::Base* p_component) const;
        void destroyAll();
        bool isEmpty() const;
        u32 getNumOfComponent() const;
        nGraphComponent::Base* getOutput() const;
        void rebuildListID();
        nGraphComponent::Base* createComponent(const MtDTI& dti);
        void deleteComponent(nGraphComponent::Base* p_base);
        u32 count(nGraphComponent::Base::Type type) const;
        nGraphComponent::Base* getFirst(nGraphComponent::Base::Type type) const;
        nGraphComponent::Base* getNext(nGraphComponent::Base::Type type, nGraphComponent::Base* p_component) const;
        nGraphComponent::Base* getComponentByID(u32 id) const;
    private:
        void detachComponent(nGraphComponent::Base* p_component);
        void rebuildOutput();
    private:
        nGraphComponent::Base* mpFirst;  // offset: 0x0
        nGraphComponent::Base* mpLast;  // offset: 0x8
        nGraphComponent::Base* mpOutput;  // offset: 0x10
        u32 mNumOfComponent;  // offset: 0x18
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Mul : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Mul(MtVariable::Type type);
        virtual ~Mul();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        MtVariable& getValue();
        void setValue(const MtVariable&);
        nGraphComponent::Port* getInputA();
        nGraphComponent::Port* getInputB();
        nGraphComponent::Port* getOutput();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtVariable mValue;  // offset: 0x3c
        nGraphComponent::Port mInputA;  // offset: 0x48
        nGraphComponent::Port mInputB;  // offset: 0x70
        nGraphComponent::Port mOutput;  // offset: 0x98
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Oscillator : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Oscillator();
        virtual ~Oscillator();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        nGraphComponent::Port* getOutput();
        MtOscillator& getOscillator();
        void setOscillator(const MtOscillator&);
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtOscillator mOscillator;  // offset: 0x40
        nGraphComponent::Port mOutput;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Sub : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Sub(MtVariable::Type type);
        virtual ~Sub();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        MtVariable& getValue();
        void setValue(const MtVariable&);
        nGraphComponent::Port* getInputA();
        nGraphComponent::Port* getInputB();
        nGraphComponent::Port* getOutput();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtVariable mValue;  // offset: 0x3c
        nGraphComponent::Port mInputA;  // offset: 0x48
        nGraphComponent::Port mInputB;  // offset: 0x70
        nGraphComponent::Port mOutput;  // offset: 0x98
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Variable : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Variable(MtVariable::Type type);
        virtual ~Variable();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        MtVariable& getValue();
        void setValue(const MtVariable&);
        nGraphComponent::Port* getOutput();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtVariable mValue;  // offset: 0x3c
        nGraphComponent::Port mOutput;  // offset: 0x48
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

namespace nGraphComponent {
    class Add : public nGraphComponent::Base
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Add(MtVariable::Type type);
        virtual ~Add();
        virtual void move(f32 delta_time);  // vtable slot 6
        virtual void draw(cDraw* p_draw);  // vtable slot 7
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
        virtual nGraphComponent::UIEntity* createGraphUI();  // vtable slot 8
        MtVariable& getValue();
        void setValue(const MtVariable&);
        nGraphComponent::Port* getInputA();
        nGraphComponent::Port* getInputB();
        nGraphComponent::Port* getOutput();
    protected:
        virtual void createPortList();  // vtable slot 9
    protected:
        MtVariable mValue;  // offset: 0x3c
        nGraphComponent::Port mInputA;  // offset: 0x48
        nGraphComponent::Port mInputB;  // offset: 0x70
        nGraphComponent::Port mOutput;  // offset: 0x98
    public:
        static MyDTI DTI;
    };
}  // namespace nGraphComponent

inline void* nGraphComponent::Add::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Base::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::BaseMap::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Color::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Div::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Edge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nGraphComponent::Edge::~Edge() {
    disconnect();
}

inline void* nGraphComponent::Filter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Mul::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Oscillator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Sub::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* nGraphComponent::Variable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nGraphComponent::Base::Base() : mEnable(true), mType(UNKNOWN), mObjectListID(0) {
    // unproven
}

inline nGraphComponent::Base::Base(nGraphComponent::Base::Type type) : mEnable(true), mType(type), mObjectListID(0) {
    // unproven
}

inline u32 nGraphComponent::Base::getObjectListID() const {
    return mObjectListID;
}

inline nGraphComponent::Base::Type nGraphComponent::Base::getType() const {
    // unproven
    return static_cast<Type>(mType);
}

inline bool nGraphComponent::Base::isEnable() const {
    return mEnable;
}

inline nGraphComponent::Base::ListAttr::ListAttr() {
    // unproven
    mpPrev = nullptr;
    mpNext = nullptr;
    mpList = nullptr;
}

inline nGraphComponent::Base::ListAttr::~ListAttr() {
    // unproven
}

inline nGraphComponent::Edge::Edge() : mResult(MtVariable::UINT), mpObject0(nullptr), mpPort0(nullptr), mpObject1(nullptr), mpPort1(nullptr) {
    mType = EDGE;
}

inline void nGraphComponent::Edge::disconnect() {
    // unproven
    mpObject0 = nullptr;
    mpObject1 = nullptr;
    if (mpPort0 != nullptr) {
        mpPort0->mpEdge = nullptr;
        mpPort0 = nullptr;
    }
    if (mpPort1 != nullptr) {
        mpPort1->mpEdge = nullptr;
        mpPort1 = nullptr;
    }
}

inline MtAllocator* nGraphComponent::Edge::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Edge::DTI);
}

inline nGraphComponent::Base* nGraphComponent::Edge::getObject0() const {
    return mpObject0;
}

inline nGraphComponent::Base* nGraphComponent::Edge::getObject1() const {
    return mpObject1;
}

inline nGraphComponent::Port* nGraphComponent::Edge::getPort0() const {
    return mpPort0;
}

inline nGraphComponent::Port* nGraphComponent::Edge::getPort1() const {
    return mpPort1;
}

inline const MtVariable& nGraphComponent::Edge::getResult() const {
    // unproven
    return mResult;
}

inline void nGraphComponent::Edge::setResult(MtVariable& var) {
    // unproven
    mResult = var;
}

inline nGraphComponent::List::List() {
    // unproven
    mpFirst = nullptr;
    mpLast = nullptr;
    mpOutput = nullptr;
    mNumOfComponent = 0;
}

inline u32 nGraphComponent::List::count(nGraphComponent::Base::Type type) const {
    u32 n = 0;
    for (nGraphComponent::Base* p = mpFirst; p != nullptr; p = p->mListAttr.mpNext) { if (p->getType() == type) { ++n; } }
    return n;
}

inline nGraphComponent::Base* nGraphComponent::List::getFirst() const {
    return mpFirst;
}

inline nGraphComponent::Base* nGraphComponent::List::getFirst(nGraphComponent::Base::Type type) const {
    nGraphComponent::Base* p = mpFirst;
    while (p != nullptr && p->getType() != type) { p = p->mListAttr.mpNext; }
    return p;
}

inline nGraphComponent::Base* nGraphComponent::List::getNext(nGraphComponent::Base* p_component) const {
    return p_component->mListAttr.mpNext;
}

inline nGraphComponent::Base* nGraphComponent::List::getNext(nGraphComponent::Base::Type type, nGraphComponent::Base* p_component) const {
    // unproven
    nGraphComponent::Base* p = p_component->mListAttr.mpNext;
    while (p != nullptr) {
        if (p->getType() == type) {
            return p;
        }
    }
    return nullptr;
}

inline u32 nGraphComponent::List::getNumOfComponent() const {
    return mNumOfComponent;
}

inline nGraphComponent::Base* nGraphComponent::List::getOutput() const {
    return mpOutput;
}

inline nGraphComponent::List::~List() {
    // unproven
    destroyAll();
}

inline nGraphComponent::Port::Port(nGraphComponent::Port::PortType tt) : mType(tt), mName("NoName"), mID(0), mpEdge(nullptr), mpNext(nullptr) {
    // unproven
}

inline void nGraphComponent::Port::disconnect() {
    // unproven
    if (mpEdge != nullptr) {
        delete mpEdge;
        mpEdge = nullptr;
    }
}

inline nGraphComponent::Edge* nGraphComponent::Port::getEdge() {
    // unproven
    return mpEdge;
}

inline u32 nGraphComponent::Port::getID() const {
    return mID;
}

inline nGraphComponent::Port::~Port() {
    // unproven
    disconnect();
}

inline nGraphComponent::PortList::PortList() {
    // unproven
    mpFirst = nullptr;
    mpLast = nullptr;
}

inline nGraphComponent::PortList::~PortList() {
    // unproven
}

inline void nGraphComponent::Add::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Add::DTI)->memFree(p_addr);
}

inline void nGraphComponent::BaseMap::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::BaseMap::DTI)->memFree(p_addr);
}

inline void* nGraphComponent::Color::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nGraphComponent::Color::DTI)->memAlloc(sz, align, ::nGraphComponent::Color::DTI.::MtDTI::mID);
}

inline void nGraphComponent::Color::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Color::DTI)->memFree(p_addr);
}

inline void nGraphComponent::Div::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Div::DTI)->memFree(p_addr);
}

inline void nGraphComponent::Filter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Filter::DTI)->memFree(p_addr);
}

inline void nGraphComponent::Mul::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Mul::DTI)->memFree(p_addr);
}

inline void nGraphComponent::Oscillator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Oscillator::DTI)->memFree(p_addr);
}

inline void nGraphComponent::Sub::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Sub::DTI)->memFree(p_addr);
}

inline void nGraphComponent::Variable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nGraphComponent::Variable::DTI)->memFree(p_addr);
}
