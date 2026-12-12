struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e6 = vec4<f32>(-1f, 1f, 0f, 0f);
    r0_.x = _e6.x;
    r0_.y = _e6.y;
    let _e13 = r0_;
    let _e17 = c[6];
    r1_ = (_e13.xyyy * _e17);
    let _e21 = v0_;
    r2_ = ((_e21.xyzx * vec4<f32>(-1f, 1f, 0f, 0f).yyyz) + vec4<f32>(-1f, 1f, 0f, 0f).zzzy);
    let _e39 = r1_;
    let _e41 = r2_;
    r0_.z = vec4(dot(_e39, _e41)).z;
    let _e48 = r0_;
    let _e52 = c[2];
    r1_ = (_e48.zzzz * _e52);
    let _e56 = r0_;
    let _e60 = c[5];
    r3_ = (_e56.xyyy * _e60);
    let _e64 = r3_;
    let _e66 = r2_;
    r0_.z = vec4(dot(_e64, _e66)).z;
    let _e73 = r0_;
    let _e77 = c[1];
    let _e79 = r1_;
    r1_ = ((_e73.zzzz * _e77) + _e79);
    let _e84 = r0_;
    let _e88 = c[7];
    r0_ = (_e84.xyyy * _e88);
    let _e92 = r0_;
    let _e94 = r2_;
    r0_.x = vec4(dot(_e92, _e94)).x;
    let _e101 = r0_;
    let _e105 = c[3];
    let _e107 = r1_;
    r0_ = ((_e101.xxxx * _e105) + _e107);
    let _e112 = r0_;
    let _e115 = c[4];
    r0_ = (_e112 + _e115);
    let _e120 = c[9];
    let _e123 = r0_;
    let _e127 = r0_;
    o0_.x = ((_e120.xxxx * -(_e123.wwww)) + _e127.xxxx).x;
    let _e136 = c[9];
    let _e139 = r0_;
    let _e142 = r0_;
    o0_.y = ((_e136.yyyy * _e139.wwww) + _e142.yyyy).y;
    let _e150 = r0_;
    let _e154 = c[8];
    o0_.z = (_e150.zzzz + _e154.zzzz).z;
    let _e161 = r0_;
    o0_.w = _e161.wwww.w;
    let _e167 = r0_;
    let _e168 = _e167.zwzw;
    o1_.x = _e168.x;
    o1_.y = _e168.y;
    let _e175 = o0_;
    let _e177 = o1_;
    return Output(_e175, _e177);
}
