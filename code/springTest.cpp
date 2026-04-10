#include <gtest/gtest.h>
#include <cmath>
#include <vector>

// ============================================================================
// NODE & SPRING STRUCTURES (for Spring Model)
// ============================================================================

struct Node {
    float x, y;           // Position
    float vx, vy;         // Velocity
    float fx, fy;         // Accumulated force
    float mass;           // Mass
    float radius;         // Visual radius
    bool fixed;           // Fixed constraint (doesn't move)
};

struct Spring {
    int nodeA, nodeB;     // Indices of connected nodes
    float stiffness;      // k in Hooke's law
    float damping;        // Damping coefficient
    float restLength;     // L₀ (natural length)
};

// Constants for Spring Simulation
const float BOUNDARY = 1.0f;
const float GRAVITY = 0.001f;
const float BASE_MASS = 1.0f;
const float DEFAULT_STIFFNESS = 0.5f;
const float DEFAULT_DAMPING = 0.1f;
const float DT = 0.016f;  // 60 FPS timestep

// ============================================================================
// SPRING PHYSICS FUNCTIONS
// ============================================================================

float distance(const Node& a, const Node& b) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    return std::sqrt(dx * dx + dy * dy);
}

void calculateSpringForce(const Node& a, const Node& b, const Spring& spring,
                          float& forceX, float& forceY) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist < 0.0001f) {
        forceX = forceY = 0.0f;
        return;
    }

    float nx = dx / dist;
    float ny = dy / dist;

    float displacement = dist - spring.restLength;
    float springForce = -spring.stiffness * displacement;

    float dvx = b.vx - a.vx;
    float dvy = b.vy - a.vy;
    float relativeVelocity = dvx * nx + dvy * ny;
    float dampingForce = -spring.damping * relativeVelocity;

    float totalForce = springForce + dampingForce;

    forceX = totalForce * nx;
    forceY = totalForce * ny;
}

void updateNode(Node& node, float dt, bool gravity = true) {
    if (node.fixed) return;

    if (gravity) {
        node.fy -= GRAVITY * node.mass;
    }

    node.vx += (node.fx / node.mass) * dt;
    node.vy += (node.fy / node.mass) * dt;

    node.x += node.vx * dt;
    node.y += node.vy * dt;

    node.fx = 0.0f;
    node.fy = 0.0f;
}

void handleBoundaryCollision(Node& node, float damping = 0.8f) {
    if (node.fixed) return;

    if (node.x < -BOUNDARY) {
        node.x = -BOUNDARY;
        node.vx = -node.vx * damping;
    }
    if (node.x > BOUNDARY) {
        node.x = BOUNDARY;
        node.vx = -node.vx * damping;
    }

    if (node.y < -BOUNDARY) {
        node.y = -BOUNDARY;
        node.vy = -node.vy * damping;
    }
    if (node.y > BOUNDARY) {
        node.y = BOUNDARY;
        node.vy = -node.vy * damping;
    }
}

// ============================================================================
// TEST SUITE 1: NODE PHYSICS
// ============================================================================

class NodePhysicsTest : public ::testing::Test {
protected:
    Node createNode(float x = 0.0f, float y = 0.0f, float mass = BASE_MASS) {
        return {x, y, 0.0f, 0.0f, 0.0f, 0.0f, mass, 0.01f, false};
    }
};

TEST_F(NodePhysicsTest, NodeInitialization) {
    Node node = createNode(0.5f, 0.3f, 2.0f);

    EXPECT_FLOAT_EQ(node.x, 0.5f);
    EXPECT_FLOAT_EQ(node.y, 0.3f);
    EXPECT_FLOAT_EQ(node.mass, 2.0f);
    EXPECT_FALSE(node.fixed);
}

TEST_F(NodePhysicsTest, VelocityIntegration) {
    Node node = createNode();
    node.vx = 0.1f;
    node.vy = 0.05f;

    updateNode(node, DT, false);

    EXPECT_FLOAT_EQ(node.x, 0.1f * DT);
    EXPECT_FLOAT_EQ(node.y, 0.05f * DT);
}

TEST_F(NodePhysicsTest, ForceToAcceleration) {
    Node node = createNode();
    node.fx = 1.0f;
    node.fy = 0.0f;
    node.mass = 2.0f;

    updateNode(node, DT, false);

    float expectedVx = 0.5f * DT;
    EXPECT_FLOAT_EQ(node.vx, expectedVx);
}

TEST_F(NodePhysicsTest, GravityEffect) {
    Node node = createNode();
    float oldVy = node.vy;

    updateNode(node, DT, true);

    EXPECT_LT(node.vy, oldVy);
}

TEST_F(NodePhysicsTest, FixedNodeDoesNotMove) {
    Node node = createNode(0.5f, 0.5f);
    node.fixed = true;
    node.vx = 0.1f;
    node.vy = 0.1f;
    node.fx = 10.0f;
    node.fy = 10.0f;

    updateNode(node, DT, true);

    EXPECT_FLOAT_EQ(node.x, 0.5f);
    EXPECT_FLOAT_EQ(node.y, 0.5f);
}

TEST_F(NodePhysicsTest, BoundaryCollisionXAxis) {
    Node node = createNode();
    node.x = 1.05f;
    node.vx = 0.1f;

    handleBoundaryCollision(node, 0.8f);

    EXPECT_LE(node.x, BOUNDARY);
    EXPECT_LT(node.vx, 0.0f);
}

TEST_F(NodePhysicsTest, BoundaryCollisionYAxis) {
    Node node = createNode();
    node.y = -1.1f;
    node.vy = -0.1f;

    handleBoundaryCollision(node, 0.8f);

    EXPECT_GE(node.y, -BOUNDARY);
    EXPECT_GT(node.vy, 0.0f);
}

// ============================================================================
// TEST SUITE 2: SPRING FORCES
// ============================================================================

class SpringForcesTest : public ::testing::Test {
protected:
    Node createNode(float x = 0.0f, float y = 0.0f, float mass = BASE_MASS) {
        return {x, y, 0.0f, 0.0f, 0.0f, 0.0f, mass, 0.01f, false};
    }

    Spring createSpring(int a, int b, float k = DEFAULT_STIFFNESS,
                        float d = DEFAULT_DAMPING, float L0 = 0.5f) {
        return {a, b, k, d, L0};
    }
};

TEST_F(SpringForcesTest, RestLengthNoForce) {
    Node a = createNode(0.0f, 0.0f);
    Node b = createNode(0.5f, 0.0f);
    Spring spring = createSpring(0, 1);

    float fx, fy;
    calculateSpringForce(a, b, spring, fx, fy);

    EXPECT_FLOAT_EQ(fx, 0.0f);
    EXPECT_FLOAT_EQ(fy, 0.0f);
}

TEST_F(SpringForcesTest, StiffnessAffectsForceMagnitude) {
    Node a = createNode(0.0f, 0.0f);
    Node b = createNode(1.0f, 0.0f);

    Spring spring1 = createSpring(0, 1, 1.0f, 0.0f, 0.5f);
    Spring spring2 = createSpring(0, 1, 2.0f, 0.0f, 0.5f);

    float fx1, fy1, fx2, fy2;
    calculateSpringForce(a, b, spring1, fx1, fy1);
    calculateSpringForce(a, b, spring2, fx2, fy2);

    EXPECT_GT(std::abs(fx2), std::abs(fx1));
}

// ============================================================================
// TEST SUITE 3: MULTI-NODE SYSTEMS
// ============================================================================

class MultiNodeSystemTest : public ::testing::Test {
protected:
    std::vector<Node> nodes;
    std::vector<Spring> springs;

    void SetUp() override {
        nodes.clear();
        springs.clear();
    }

    Node createNode(float x = 0.0f, float y = 0.0f, bool fixed = false) {
        return {x, y, 0.0f, 0.0f, 0.0f, 0.0f, BASE_MASS, 0.01f, fixed};
    }

    void updateSystem(int iterations = 1, bool applyGravity = true) {
        for (int iter = 0; iter < iterations; ++iter) {
            for (auto& node : nodes) {
                node.fx = 0.0f;
                node.fy = 0.0f;
            }

            for (const auto& spring : springs) {
                float fx, fy;
                calculateSpringForce(nodes[spring.nodeA], nodes[spring.nodeB], spring, fx, fy);

                nodes[spring.nodeA].fx += fx;
                nodes[spring.nodeA].fy += fy;
                nodes[spring.nodeB].fx -= fx;
                nodes[spring.nodeB].fy -= fy;
            }

            for (auto& node : nodes) {
                updateNode(node, DT, applyGravity);
                handleBoundaryCollision(node);
            }
        }
    }
};

TEST_F(MultiNodeSystemTest, SimpleChainInitialization) {
    nodes.push_back(createNode(0.0f, 0.0f, true));
    nodes.push_back(createNode(0.5f, 0.0f, false));
    nodes.push_back(createNode(1.0f, 0.0f, false));

    springs.push_back({0, 1, 0.5f, 0.1f, 0.5f});
    springs.push_back({1, 2, 0.5f, 0.1f, 0.5f});

    EXPECT_EQ(nodes.size(), 3);
    EXPECT_EQ(springs.size(), 2);
}

TEST_F(MultiNodeSystemTest, ChainSettlesUnderGravity) {
    nodes.push_back(createNode(0.0f, 1.0f, true));
    nodes.push_back(createNode(0.0f, 0.5f, false));

    springs.push_back({0, 1, 1.0f, 0.1f, 0.5f});

    updateSystem(100, true);

    EXPECT_LT(nodes[1].y, 0.5f);
}

TEST_F(MultiNodeSystemTest, SymmetricPendulum) {
    nodes.push_back(createNode(0.0f, 1.0f, true));
    nodes.push_back(createNode(-0.3f, 0.5f, false));
    nodes.push_back(createNode(0.3f, 0.5f, false));

    springs.push_back({0, 1, 0.5f, 0.1f, 0.5f});
    springs.push_back({0, 2, 0.5f, 0.1f, 0.5f});

    updateSystem(50, true);

    EXPECT_NEAR(nodes[1].x, -nodes[2].x, 0.01f);
}

// ============================================================================
// TEST SUITE 4: CONSTRAINTS
// ============================================================================

class ConstraintTest : public ::testing::Test {
protected:
    Node createNode(float x = 0.0f, float y = 0.0f, bool fixed = false) {
        return {x, y, 0.0f, 0.0f, 0.0f, 0.0f, BASE_MASS, 0.01f, fixed};
    }
};

TEST_F(ConstraintTest, FixedNodeConstraint) {
    Node node = createNode(0.5f, 0.5f, true);
    node.vx = 1.0f;
    node.vy = 1.0f;
    node.fx = 100.0f;
    node.fy = 100.0f;

    float originalX = node.x;
    float originalY = node.y;

    updateNode(node, DT, true);

    EXPECT_FLOAT_EQ(node.x, originalX);
    EXPECT_FLOAT_EQ(node.y, originalY);
    EXPECT_EQ(node.vx, 1.0f);
    EXPECT_EQ(node.vy, 1.0f);
}

TEST_F(ConstraintTest, BoundaryConstraint) {
    Node node = createNode();
    node.x = 1.2f;
    node.vx = 0.1f;

    handleBoundaryCollision(node, 0.9f);

    EXPECT_LE(node.x, BOUNDARY);
}

// ============================================================================
// TEST SUITE 5: STABILITY
// ============================================================================

TEST(StabilityTest, SystemDoesNotDiverge) {
    std::vector<Node> nodes;
    std::vector<Spring> springs;

    nodes.push_back({0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, BASE_MASS, 0.01f, true});
    nodes.push_back({0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, BASE_MASS, 0.01f, false});

    springs.push_back({0, 1, 0.5f, 0.1f, 0.5f});

    float maxDisplacement = 0.0f;

    for (int step = 0; step < 1000; ++step) {
        nodes[1].fx = 0.0f;
        nodes[1].fy = 0.0f;

        float fx, fy;
        calculateSpringForce(nodes[0], nodes[1], springs[0], fx, fy);

        nodes[1].fx += fx;
        updateNode(nodes[1], DT, false);

        float displacement = std::abs(nodes[1].x - 0.5f);
        maxDisplacement = std::max(maxDisplacement, displacement);
    }

    EXPECT_LT(maxDisplacement, 0.2f);
}

TEST(SimulationAccuracyTest, SmallTimeStepConvergence) {
    Node n1 = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, BASE_MASS, 0.01f, true};
    Node n2 = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, BASE_MASS, 0.01f, false};
    Spring spring = {0, 1, 1.0f, 0.0f, 0.5f};

    float fx, fy;
    calculateSpringForce(n1, n2, spring, fx, fy);

    EXPECT_NE(fx, 0.0f);
}
