namespace Monster
{
    enum MonsterType
    {
        orc,
        goblin,
        troll,
        ogre,
        skeleton,
    };
}

int main()
{
    /*
    Because MonsterType is an unscoped enumeration, its enumerators (e.g. troll) are placed into namespace of the enumeration itself (which in this case is namespace Monster). Thus, we can access troll as Monster::troll.
    由于 MonsterType 是一个无作用域枚举，其枚举项（例如 troll ）会被放入枚举自身的命名空间（此处为 namespace Monster ）。因此，我们可以通过 Monster::troll 来访问 troll 。

    Because unscoped enumerations also put their enumerators into their own namespace, troll can also be accessed as Monster::MonsterType::troll. However, there is no real benefit to doing so.
    由于无作用域枚举也会将其枚举项放入自身的命名空间， troll 也可以通过 Monster::MonsterType::troll 来访问。不过这样做并没有实际的好处。
    */
    // We use [[maybe_unused]] to avoid warnings about unused variables
    // You could also output the monster instead
    [[maybe_unused]] Monster::MonsterType monster{Monster::troll};

    return 0;
}