#pragma once
#include <vector>
#include <memory>
#include <functional>
#include <utility>

enum class Status { Success, Failure, Running };

class BTNode {
public:
    virtual ~BTNode() = default;
    virtual Status Tick() = 0;
};

// Essaie les enfants dans l'ordre, s'arrête au premier qui ne Fail pas.
class Selector : public BTNode {
public:
    explicit Selector(std::vector<std::unique_ptr<BTNode>> children) : mChildren(std::move(children)) {}
    Status Tick() override {
        for (auto& child : mChildren) {
            Status s = child->Tick();
            if (s != Status::Failure) return s;
        }
        return Status::Failure;
    }
private:
    std::vector<std::unique_ptr<BTNode>> mChildren;
};

// Exécute les enfants dans l'ordre, s'arrête au premier qui ne Succeed pas.
class Sequence : public BTNode {
public:
    explicit Sequence(std::vector<std::unique_ptr<BTNode>> children) : mChildren(std::move(children)) {}
    Status Tick() override {
        for (auto& child : mChildren) {
            Status s = child->Tick();
            if (s != Status::Success) return s;
        }
        return Status::Success;
    }
private:
    std::vector<std::unique_ptr<BTNode>> mChildren;
};

// Inverse Success <-> Failure (utile pour "!IsMapFullyExplored()" par exemple)
class Inverter : public BTNode {
public:
    explicit Inverter(std::unique_ptr<BTNode> child) : mChild(std::move(child)) {}
    Status Tick() override {
        Status s = mChild->Tick();
        if (s == Status::Success) return Status::Failure;
        if (s == Status::Failure) return Status::Success;
        return Status::Running;
    }
private:
    std::unique_ptr<BTNode> mChild;
};

// Feuille : une condition pure (aucun effet de bord), renvoie Success/Failure selon un bool
class ConditionNode : public BTNode {
public:
    explicit ConditionNode(std::function<bool()> fn) : mFn(std::move(fn)) {}
    Status Tick() override { return mFn() ? Status::Success : Status::Failure; }
private:
    std::function<bool()> mFn;
};

// Feuille : une action avec effet de bord (modifie mOrder, l'état du bot...)
class ActionNode : public BTNode {
public:
    explicit ActionNode(std::function<bool()> fn) : mFn(std::move(fn)) {}
    Status Tick() override { return mFn() ? Status::Success : Status::Failure; }
private:
    std::function<bool()> mFn;
};

// Helpers variadiques pour écrire l'arbre de façon lisible, sans construire le vector à la main
template<typename... Args>
std::unique_ptr<BTNode> MakeSelector(Args... children) {
    std::vector<std::unique_ptr<BTNode>> v;
    (v.push_back(std::move(children)), ...);
    return std::make_unique<Selector>(std::move(v));
}

template<typename... Args>
std::unique_ptr<BTNode> MakeSequence(Args... children) {
    std::vector<std::unique_ptr<BTNode>> v;
    (v.push_back(std::move(children)), ...);
    return std::make_unique<Sequence>(std::move(v));
}

inline std::unique_ptr<BTNode> MakeInverter(std::unique_ptr<BTNode> child) {
    return std::make_unique<Inverter>(std::move(child));
}