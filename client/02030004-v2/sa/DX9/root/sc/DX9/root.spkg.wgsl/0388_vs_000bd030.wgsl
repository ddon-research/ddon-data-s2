struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> v3_: vec4<f32>;
var<private> v4_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> r3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>, @location(2) in_v2_: vec4<f32>, @location(3) in_v3_: vec4<f32>, @location(4) in_v4_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    v3_ = in_v3_;
    v4_ = in_v4_;
    let _e12 = c[6];
    let _e15 = v3_;
    r0_ = (_e12.yyyy * _e15);
    let _e20 = c[6];
    let _e23 = v2_;
    let _e25 = r0_;
    r0_ = ((_e20.xxxx * _e23) + _e25);
    let _e31 = c[6];
    let _e34 = v4_;
    let _e36 = r0_;
    r0_ = ((_e31.zzzz * _e34) + _e36);
    let _e44 = vec4<f32>(0f, 1f, 0f, 0f);
    r1_.x = _e44.x;
    r1_.y = _e44.y;
    let _e52 = c[6];
    let _e55 = r1_;
    let _e58 = r0_;
    r0_ = ((_e52.wwww * _e55.xxxy) + _e58);
    let _e63 = v0_;
    r2_ = ((_e63.xyzx * vec4<f32>(0f, 1f, 0f, 0f).yyyx) + vec4<f32>(0f, 1f, 0f, 0f).xxxy);
    let _e81 = r0_;
    let _e83 = r2_;
    r0_.x = vec4(dot(_e81, _e83)).x;
    let _e90 = r0_;
    let _e94 = c[2];
    r0_ = (_e90.xxxx * _e94);
    let _e99 = c[5];
    let _e102 = v3_;
    r3_ = (_e99.yyyy * _e102);
    let _e107 = c[5];
    let _e110 = v2_;
    let _e112 = r3_;
    r3_ = ((_e107.xxxx * _e110) + _e112);
    let _e118 = c[5];
    let _e121 = v4_;
    let _e123 = r3_;
    r3_ = ((_e118.zzzz * _e121) + _e123);
    let _e129 = c[5];
    let _e132 = r1_;
    let _e135 = r3_;
    r3_ = ((_e129.wwww * _e132.xxxy) + _e135);
    let _e140 = r3_;
    let _e142 = r2_;
    r1_.z = vec4(dot(_e140, _e142)).z;
    let _e149 = r1_;
    let _e153 = c[1];
    let _e155 = r0_;
    r0_ = ((_e149.zzzz * _e153) + _e155);
    let _e161 = c[7];
    let _e164 = v3_;
    r3_ = (_e161.yyyy * _e164);
    let _e169 = c[7];
    let _e172 = v2_;
    let _e174 = r3_;
    r3_ = ((_e169.xxxx * _e172) + _e174);
    let _e180 = c[7];
    let _e183 = v4_;
    let _e185 = r3_;
    r3_ = ((_e180.zzzz * _e183) + _e185);
    let _e191 = c[7];
    let _e194 = r1_;
    let _e197 = r3_;
    r1_ = ((_e191.wwww * _e194.xxxy) + _e197);
    let _e202 = r1_;
    let _e204 = r2_;
    r1_.x = vec4(dot(_e202, _e204)).x;
    let _e211 = r1_;
    let _e215 = c[3];
    let _e217 = r0_;
    r0_ = ((_e211.xxxx * _e215) + _e217);
    let _e222 = r0_;
    let _e225 = c[4];
    r0_ = (_e222 + _e225);
    let _e230 = c[8];
    let _e233 = r0_;
    let _e237 = r0_;
    o0_.x = ((_e230.xxxx * -(_e233.wwww)) + _e237.xxxx).x;
    let _e246 = c[8];
    let _e249 = r0_;
    let _e252 = r0_;
    o0_.y = ((_e246.yyyy * _e249.wwww) + _e252.yyyy).y;
    let _e260 = r0_;
    o0_.z = _e260.z;
    o0_.w = _e260.w;
    let _e267 = r0_;
    let _e268 = _e267.zwzw;
    o1_.x = _e268.x;
    o1_.y = _e268.y;
    o2_ = vec4<f32>(0f, 1f, 0f, 0f).xxxy;
    let _e282 = v1_;
    o3_ = _e282.xyxy;
    let _e286 = o0_;
    let _e288 = o1_;
    let _e290 = o2_;
    let _e292 = o3_;
    return Output(_e286, _e288, _e290, _e292);
}
