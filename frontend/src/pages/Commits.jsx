import { useState, useEffect } from "react";
import { useNavigate } from "react-router-dom";

import Header from "../components/Header";
import Sidebar from "../components/SideBar";
import CommitList from "../components/CommitList";

function Commits() {

    const navigate = useNavigate();

    const [commits, setCommits] = useState([]);

    const [loading, setLoading] = useState(true);

    const [error, setError] = useState("");


    // Fetch commits from backend
    const fetchCommits = async () => {

        try {

            setLoading(true);
            setError("");

            const response = await fetch("/api/commits");

            const data = await response.json();

            if (!response.ok) {
                throw new Error(data.message || "Unable to fetch commits");
            }

            setCommits(data.commits || []);

        }
        catch (err) {

            setError(err.message);

        }
        finally {

            setLoading(false);

        }

    };


    useEffect(() => {

        fetchCommits();

    }, []);


    // Open individual commit
    const handleCommitClick = (commit) => {

        navigate(`/repo/commit/${commit.hash}`);

    };


    return (

        <div className="app">

            <Header />

            <div className="layout">

                <Sidebar />

                <main className="main-content">

                    <div className="page-breadcrumb">
                        Version_Control_System / Commits
                    </div>


                    <h2>Commit History</h2>


                    {loading && (

                        <p>Loading commit history...</p>

                    )}


                    {error && (

                        <div>

                            <p>Error: {error}</p>

                            <button onClick={fetchCommits}>
                                Retry
                            </button>

                        </div>

                    )}


                    {!loading && !error && commits.length === 0 && (

                        <p>No commits found. Create your first commit!</p>

                    )}


                    {!loading && !error && commits.length > 0 && (

                        <CommitList
                            commits={commits}
                            onCommitClick={handleCommitClick}
                        />

                    )}

                </main>

            </div>

        </div>

    );

}

export default Commits;