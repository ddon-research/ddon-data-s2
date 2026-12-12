struct Output {
    @location(0) out_8_0_: vec4<f32>,
    @builtin(frag_depth) out_9_0_: f32,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;
var<private> oDepth: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e9 = v1_;
    let _e11 = (_e6.zwzw * _e9.yyyy);
    r0_.x = _e11.x;
    r0_.y = _e11.y;
    let _e18 = v1_;
    let _e22 = c[1];
    let _e25 = r0_;
    let _e27 = ((_e18.xxxx * _e22.zwzw) + _e25);
    r0_.x = _e27.x;
    r0_.y = _e27.y;
    let _e34 = v0_;
    let _e39 = textureSample(t0_, s0_, _e34.xy);
    r1_ = _e39;
    let _e42 = r1_;
    r0_.z = vec4(dot(_e42.xyz, vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0.5019608f).xyz)).z;
    let _e56 = r0_;
    let _e60 = c[3];
    let _e63 = r0_;
    let _e65 = ((_e56.zzzz * _e60.zwzw) + _e63);
    r0_.x = _e65.x;
    r0_.y = _e65.y;
    let _e72 = r0_;
    let _e75 = c[4];
    let _e77 = (_e72 + _e75.zwzw);
    r0_.x = _e77.x;
    r0_.y = _e77.y;
    let _e84 = r0_;
    r0_.y = vec4((1f / _e84.yyyy.w)).y;
    let _e94 = r0_;
    let _e97 = r0_;
    r0_.x = (_e94.yyyy * _e97.xxxx).x;
    let _e104 = r0_;
    let _e109 = c[10];
    let _e113 = c[10];
    oC0_.z = ((-(_e104.xxxx) * _e109.xxxx) + -(_e113.yyyy)).z;
    let _e123 = c[6];
    let _e125 = v1_;
    let _e127 = (_e123 * _e125.yyyy);
    r0_.x = _e127.x;
    r0_.y = _e127.y;
    r0_.w = _e127.w;
    let _e136 = v1_;
    let _e140 = c[5];
    let _e142 = r0_;
    let _e144 = ((_e136.xxxx * _e140) + _e142);
    r0_.x = _e144.x;
    r0_.y = _e144.y;
    r0_.w = _e144.w;
    let _e153 = r0_;
    let _e157 = c[7];
    let _e159 = r0_;
    let _e161 = ((_e153.zzzz * _e157) + _e159);
    r0_.x = _e161.x;
    r0_.y = _e161.y;
    r0_.w = _e161.w;
    let _e170 = r0_;
    oDepth.x = _e170.zzzz.x;
    let _e176 = r0_;
    let _e180 = c[8];
    let _e182 = (_e176.xyww + _e180.xyww);
    r0_.x = _e182.x;
    r0_.y = _e182.y;
    r0_.z = _e182.z;
    let _e191 = r0_;
    r0_.z = vec4((1f / _e191.zzzz.w)).z;
    let _e201 = r0_;
    let _e203 = r0_;
    let _e207 = c[9];
    let _e209 = ((_e201 * _e203.zzzz) + _e207);
    r0_.x = _e209.x;
    r0_.y = _e209.y;
    let _e216 = r0_;
    let _e219 = c[9];
    let _e223 = v0_;
    let _e225 = ((_e216 * -(_e219.zwzw)) + _e223);
    r0_.x = _e225.x;
    r0_.y = _e225.y;
    let _e232 = r0_;
    let _e235 = c[10];
    let _e238 = max(_e232, -(_e235.zzzz));
    r1_.x = _e238.x;
    r1_.y = _e238.y;
    let _e246 = c[10];
    let _e249 = r1_;
    let _e250 = min(_e246.zzzz, _e249);
    r0_.x = _e250.x;
    r0_.y = _e250.y;
    let _e258 = c[10];
    r0_.w = _e258.wwww.w;
    let _e264 = r0_;
    let _e266 = r0_;
    let _e275 = ((_e264 * _e266.wwww) + vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0.5019608f).wwww);
    oC0_.x = _e275.x;
    oC0_.y = _e275.y;
    oC0_.w = vec4<f32>(1f, 0.003921569f, 0.0000153787f, 0.5019608f).xxxx.w;
    let _e291 = oC0_;
    let _e293 = oDepth;
    return Output(_e291, _e293.x);
}
