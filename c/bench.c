__attribute__((export_name("step")))
void step(float *p, unsigned n, float dt) {
  for (unsigned i = 0; i < n; i++) {
    float *q = p + i * 4;
    float x = q[0] + q[2] * dt;
    float y = q[1] + q[3] * dt;
    if (x < 0.0f) x += 1.0f; else if (x > 1.0f) x -= 1.0f;
    if (y > 1.0f) { y -= 1.0f; q[2] = q[2] * 1.0001f; }
    if (q[2] > 0.9f) q[2] = -q[2] * 0.5f;
    q[0] = x; q[1] = y; q[3] = y;
  }
}
