struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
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
var<private> r4_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o4_: vec4<f32>;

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
    r0_.y = vec4(dot(_e81, _e83)).y;
    let _e90 = r0_;
    let _e94 = c[2];
    r3_ = (_e90.yyyy * _e94);
    let _e99 = c[5];
    let _e102 = v3_;
    r4_ = (_e99.yyyy * _e102);
    let _e107 = c[5];
    let _e110 = v2_;
    let _e112 = r4_;
    r4_ = ((_e107.xxxx * _e110) + _e112);
    let _e118 = c[5];
    let _e121 = v4_;
    let _e123 = r4_;
    r4_ = ((_e118.zzzz * _e121) + _e123);
    let _e129 = c[5];
    let _e132 = r1_;
    let _e135 = r4_;
    r4_ = ((_e129.wwww * _e132.xxxy) + _e135);
    let _e140 = r4_;
    let _e142 = r2_;
    r0_.x = vec4(dot(_e140, _e142)).x;
    let _e149 = r0_;
    let _e153 = c[1];
    let _e155 = r3_;
    r3_ = ((_e149.xxxx * _e153) + _e155);
    let _e161 = c[7];
    let _e164 = v3_;
    r4_ = (_e161.yyyy * _e164);
    let _e169 = c[7];
    let _e172 = v2_;
    let _e174 = r4_;
    r4_ = ((_e169.xxxx * _e172) + _e174);
    let _e180 = c[7];
    let _e183 = v4_;
    let _e185 = r4_;
    r4_ = ((_e180.zzzz * _e183) + _e185);
    let _e191 = c[7];
    let _e194 = r1_;
    let _e197 = r4_;
    r1_ = ((_e191.wwww * _e194.xxxy) + _e197);
    let _e202 = r1_;
    let _e204 = r2_;
    r0_.z = vec4(dot(_e202, _e204)).z;
    let _e211 = r0_;
    let _e215 = c[3];
    let _e217 = r3_;
    r1_ = ((_e211.zzzz * _e215) + _e217);
    let _e222 = r0_;
    o3_.x = _e222.x;
    o3_.y = _e222.y;
    o3_.z = _e222.z;
    let _e231 = r1_;
    let _e234 = c[4];
    r0_ = (_e231 + _e234);
    let _e239 = c[8];
    let _e242 = r0_;
    let _e246 = r0_;
    o0_.x = ((_e239.xxxx * -(_e242.wwww)) + _e246.xxxx).x;
    let _e255 = c[8];
    let _e258 = r0_;
    let _e261 = r0_;
    o0_.y = ((_e255.yyyy * _e258.wwww) + _e261.yyyy).y;
    let _e269 = r0_;
    o0_.z = _e269.z;
    o0_.w = _e269.w;
    let _e276 = r0_;
    let _e277 = _e276.zwzw;
    o1_.x = _e277.x;
    o1_.y = _e277.y;
    o2_ = vec4<f32>(0f, 1f, 0f, 0f).xxxy;
    o3_.w = vec4<f32>(0f, 1f, 0f, 0f).xxxx.w;
    let _e300 = v1_;
    o4_ = _e300.xyxy;
    let _e304 = o0_;
    let _e306 = o1_;
    let _e308 = o2_;
    let _e310 = o3_;
    let _e312 = o4_;
    return Output(_e304, _e306, _e308, _e310, _e312);
}
