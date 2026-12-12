struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e9 = v0_;
    let _e13 = c[2];
    let _e14 = mix(_e13, _e9.zwzw, _e6.zzzz);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    let _e21 = r0_;
    let _e24 = c[3];
    let _e25 = max(_e21, _e24);
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e32 = r0_;
    let _e35 = c[3];
    let _e37 = min(_e32, _e35.zwzw);
    o1_.x = _e37.x;
    o1_.y = _e37.y;
    let _e45 = c[2];
    r0_.z = _e45.z;
    r0_.w = _e45.w;
    let _e52 = r0_;
    let _e60 = r0_;
    r0_ = ((_e52.wwww * vec4<f32>(0.2f, 0.4f, 0.6f, 0.8f)) + _e60.zzzz);
    let _e66 = r0_;
    let _e69 = v0_;
    let _e73 = c[2];
    r1_ = mix(_e73.xyxy, _e69.zwzw, _e66.xxyy);
    let _e78 = r0_;
    let _e81 = v0_;
    let _e85 = c[2];
    r2_ = mix(_e85.xyxy, _e81.zwzw, _e78.zzww);
    let _e90 = r2_;
    let _e93 = c[3];
    r0_ = max(_e90, _e93.xyxy);
    let _e98 = r1_;
    let _e101 = c[3];
    r1_ = max(_e98, _e101.xyxy);
    let _e106 = r1_;
    let _e110 = c[3];
    let _e111 = min(_e106.xyxy, _e110);
    o1_.z = _e111.z;
    o1_.w = _e111.w;
    let _e118 = r1_;
    let _e122 = c[3];
    let _e124 = min(_e118.zwzw, _e122.zwzw);
    o2_.x = _e124.x;
    o2_.y = _e124.y;
    let _e131 = r0_;
    let _e135 = c[3];
    let _e136 = min(_e131.xyxy, _e135);
    o2_.z = _e136.z;
    o2_.w = _e136.w;
    let _e144 = c[2];
    let _e148 = c[2];
    r0_.x = (_e144.wwww + _e148.zzzz).x;
    let _e155 = r0_;
    let _e158 = v0_;
    let _e162 = c[2];
    let _e163 = mix(_e162, _e158.zwzw, _e155.xxxx);
    r1_.x = _e163.x;
    r1_.y = _e163.y;
    let _e170 = r1_;
    let _e173 = c[3];
    let _e174 = max(_e170, _e173);
    r0_.x = _e174.x;
    r0_.y = _e174.y;
    let _e181 = r0_;
    let _e185 = c[3];
    o3_ = min(_e181.zwxy, _e185.zwzw);
    let _e191 = c[1];
    let _e195 = v0_;
    o0_.x = (-(_e191.xxxx) + _e195.xxxx).x;
    let _e203 = c[1];
    let _e206 = v0_;
    o0_.y = (_e203.yyyy + _e206.yyyy).y;
    let _e217 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e217.z;
    o0_.w = _e217.w;
    let _e230 = v1_;
    o4_ = (vec4<f32>(0f, 1f, 0f, 0f).yyxx * _e230.xyxx);
    o5_ = vec4<f32>(0f, 1f, 0f, 0f).yxxx;
    let _e242 = o0_;
    let _e244 = o1_;
    let _e246 = o2_;
    let _e248 = o3_;
    let _e250 = o4_;
    let _e252 = o5_;
    return Output(_e242, _e244, _e246, _e248, _e250, _e252);
}
